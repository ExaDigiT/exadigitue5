"""
Select subset of rows from the Frontier componentlevel data sample and export to CSV.
Or, you can generate a dummy sample dataset.
Later, we'll want to get rid of this and read from the Obsidian database directly.

You'll need pandas==2.1.0 and pyarrow==13.0.0 for the script to work.
"""
from typing import TypeVar
import argparse
from pathlib import Path
from datetime import datetime, date, timedelta
import pandas as pd
import json, random

import numpy as np


DateType = TypeVar("DateType", date, datetime)
def date_range(start: DateType, end: DateType, step = timedelta(days=1)):
    window_start = start
    while window_start < end:
        yield window_start
        window_start += step


def generate_curve(lower_bound, upper_bound, length, scale = 1, smoothness = 10):
    """ Generate a random curve """
    def random_walk(start, l):
        y = start
        result = []
        for _ in range(l):
            result.append(y)
            y = np.clip(y + np.random.normal(scale=scale), lower_bound, upper_bound)
        return np.array(result)

    def running_mean(x, n): # Smooths the random walk curve
        return np.convolve(x, np.ones((n,)) / n)[(n - 1):-(n-1)]
    
    start = random.uniform(lower_bound, upper_bound)
    return running_mean(random_walk(start, length + smoothness - 1), smoothness)


def xname_from_pos(row, col, chassis = None, blade = None, node = None):
    if chassis == None and blade == None and node == None: # CDU
        return f"x{row}{col:02}c1"
    elif blade == None and node == None: # Chassis
        return f"x{row}{col:02}c{chassis}"
    else:
        return f"x{row}{col:02}c{chassis}s{blade}b{node}"


def cartesian_product(*arrays) -> pd.DataFrame:
    arr_count = len(arrays)
    arr = np.array(np.meshgrid(*arrays)).T.reshape(-1, arr_count)
    df = pd.DataFrame(arr).sort_values(list(range(arr_count)))
    return df


def df_to_json(df: pd.DataFrame, output: Path):
    output.mkdir(parents=True)
    df['part'] = df['timestamp'].dt.floor('5min').dt.strftime('%Y%m%dT%H%M%S')
    df['timestamp'] = df['timestamp'].astype('datetime64[s, UTC]').astype('int64')
    for key, part_df in df.groupby("part"):
        part_df = part_df \
            .sort_values(["timestamp", "xname"]) \
            .reset_index(drop=True) \
            .drop(['part'], axis='columns')
        with open(output / f"{key}.json", 'w') as file:
            json.dump(part_df.to_dict('list'), file)


PARQUET_ARGS = dict(engine='pyarrow', dtype_backend='numpy_nullable')


def generate_sample(start: datetime, end: datetime) -> dict[str, pd.DataFrame]:
    start = pd.Timestamp(start).floor('15s')
    end = pd.Timestamp(end).floor('15s')
    interval = timedelta(seconds=15)
    l = int((end - start) / interval)
    timestamps = list(date_range(start, end, step = interval))
    rows = list(range(20, 26 + 1)) # 20 because I included the cluster id in the row
    cols = list(range(0, 11 + 1))
    cdu_cols = [2, 3, 6, 9]
    chassis = list(range(0, 7 + 1))
    blades = list(range(0, 7 + 1))
    nodes = [0, 1]
    missing_cabinets = {
        'x2305',
        'x2600', 'x2604', 'x2605', 'x2606', 'x2607', 'x2608',
    }

    def apply_hostname(row: pd.Series):
        return xname_from_pos(row['row'], row['col'], row.get('chassis'), row.get('blade'), row.get('node'))

    def create_components_df(**columns) -> pd.DataFrame:
        """ Creats a df containing each timestamp and each node/chassis/cdu """
        df = cartesian_product(*columns.values())
        df = df.rename(columns=dict(zip(range(len(columns)), columns.keys())))
        df['xname'] = df.apply(apply_hostname, axis="columns")
        df = df[~df['xname'].str.startswith(tuple(missing_cabinets))]
        return df
    
    def noise(df: pd.DataFrame, missing_frac = 0.05, null_frac = 0.05):
        # Remove some random rows
        df = df.drop(df.sample(frac=missing_frac, axis="rows").index, axis='rows')
        df = df.convert_dtypes() # Use nullable dtypes
        
        # Null some more rows
        required_cols = {'timestamp', 'xname', 'row', 'col', 'chassis', 'blade', 'node'}
        cols = [c for c in df.columns if c not in required_cols]
        for col in cols:
            random_sample = df.sample(frac=null_frac, axis="rows")
            df.loc[random_sample.index, col] = pd.NA

        return df

    # CDUs
    cdu_df = create_components_df(timestamp = timestamps, row = rows, col = cdu_cols)
    cdu_df['power'] = 0.0
    for xname in cdu_df['xname'].unique():
        selection = cdu_df['xname'] == xname
        cdu_df.loc[selection, 'power'] = generate_curve(700, 9500, l, scale=10)
    cdu_df = noise(cdu_df)
    
    # Chassis
    chassis_df = create_components_df(timestamp = timestamps, row = rows, col = cols, chassis = chassis)
    rectifier_powers = ["rectifier_0_power", "rectifier_1_power", "rectifier_2_power", "rectifier_3_power"]
    chassis_df[rectifier_powers] = 0.0
    for xname in chassis_df['xname'].unique():
        selection = chassis_df['xname'] == xname
        for col in rectifier_powers:
            chassis_df.loc[selection, col] = generate_curve(700, 8000, l, scale=10)
    chassis_df = noise(chassis_df)

    # Nodes
    node_df = create_components_df(timestamp = timestamps, row = rows, col = cols, chassis = chassis, blade = blades, node = nodes)
    gpu_powers = ["gpu_0_power", "gpu_1_power", "gpu_2_power", "gpu_3_power"]
    node_df[gpu_powers] = 0.0
    for xname in node_df['xname'].unique():
        selection = node_df['xname'] == xname
        for col in gpu_powers:
            node_df.loc[selection, col] = generate_curve(0, 1070, l, scale=10)

    node_df['allocation_id'] = np.random.randint(100_000, 999_999_999)
    node_df['allocation_id'] = node_df['allocation_id'].astype('str')
    node_df = noise(node_df)

    return {
        'cduts': cdu_df,
        'chassists': chassis_df,
        'nodets': node_df,
    }
    

def process_sample(sample_path: Path) -> dict[str, pd.DataFrame]:
    """
    Process real sample from the crayex telemetry dataset
    TODO: We can use the componentsel dataset for this now which already has the columns renamed.
    """
    cdu_metrics = {
        "cdu_coolingsubsystem_0_acinput_power": "power",
    }
    cdu_df = pd.read_parquet(sample_path/'cduts', **PARQUET_ARGS,
        columns=['timestamp', 'xname',  'row', 'col', *cdu_metrics.keys()]
    )
    cdu_df = cdu_df.rename(columns=cdu_metrics)

    chassis_metrics = {
        "chassis_rectifier_0_input_power": "rectifier_0_power",
        "chassis_rectifier_1_input_power": "rectifier_1_power",
        "chassis_rectifier_2_input_power": "rectifier_2_power",
        "chassis_rectifier_3_input_power": "rectifier_3_power",
    }
    chassis_df = pd.read_parquet(sample_path/'chassists', **PARQUET_ARGS,
        columns=['timestamp', 'xname',  'row', 'col', 'chassis', *chassis_metrics.keys()]
    )
    chassis_df = chassis_df.rename(columns=chassis_metrics)

    node_mertics = {
        "allocation_id": "allocation_id",
        "node_accelerator_0_voltageregulator_0_input_power": "gpu_0_power",
        "node_accelerator_1_voltageregulator_0_input_power": "gpu_1_power",
        "node_accelerator_2_voltageregulator_0_input_power": "gpu_2_power",
        "node_accelerator_3_voltageregulator_0_input_power": "gpu_3_power",
    }
    node_df = pd.read_parquet(sample_path/'nodets', **PARQUET_ARGS,
        columns=['timestamp', 'xname',  'row', 'col', 'chassis', 'blade', 'node', *node_mertics.keys()]
    )
    node_df = node_df.rename(columns=node_mertics)

    return {
        'cduts': cdu_df,
        'chassists': chassis_df,
        'nodets': node_df,
    }


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("mode", choices=["real", "generate"])
    parser.add_argument("--input", type=Path, default="./SampleData/FrontierSample1Hr")
    parser.add_argument("--output", type=Path, default="./SampleData/FrontierSample1HrJson")
    parser.add_argument("--start", type=datetime.fromisoformat, default="2023-09-11T00:00:00+00:00")
    parser.add_argument("--end", type=datetime.fromisoformat, default="2023-09-11T01:00:00+00:00")
    args = parser.parse_args()

    if args.mode == "real":
        dfs = process_sample(args.input)
    else: # generate
        dfs = generate_sample(args.start, args.end)
    
    df_to_json(dfs['cduts'], args.output / 'cduts')
    df_to_json(dfs['chassists'], args.output / 'chassists')
    df_to_json(dfs['nodets'], args.output / 'nodets')

