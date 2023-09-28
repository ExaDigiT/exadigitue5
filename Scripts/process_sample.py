"""
Select subset of rows from the Frontier componentlevel data sample and export to CSV.
Later, we'll want to get rid of this and read from the Obsidian database directly.

You'll need pandas==2.1.0 and pyarrow==13.0.0 for the script to work.
"""

import argparse
from pathlib import Path
import pandas as pd
import json

def process_sample(sample_path: Path, output: Path):
    parquet_args = dict(engine='pyarrow', dtype_backend='numpy_nullable')
    # TODO: Need to look into which columns we actually want

    def write_sample(df: pd.DataFrame, output: Path):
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

    cdu_metrics = {
        "cdu_coolingsubsystem_0_acinput_power": "power",
    }
    cduts = pd.read_parquet(sample_path/'cduts', **parquet_args,
        columns=['timestamp', 'xname',  'row', 'col', *cdu_metrics.keys()]
    )
    cduts = cduts.rename(columns=cdu_metrics)
    write_sample(cduts, output / 'cduts')

    chassis_metrics = {
        "chassis_rectifier_0_input_power": "rectifier_0_power",
        "chassis_rectifier_1_input_power": "rectifier_1_power",
        "chassis_rectifier_2_input_power": "rectifier_2_power",
        "chassis_rectifier_3_input_power": "rectifier_3_power",
    }
    chassists = pd.read_parquet(sample_path/'chassists', **parquet_args,
        columns=['timestamp', 'xname',  'row', 'col', 'chassis', *chassis_metrics.keys()]
    )
    chassists = chassists.rename(columns=chassis_metrics)
    write_sample(chassists, output / 'chassists')

    node_mertics = {
        "allocation_id": "allocation_id",
        "node_accelerator_0_voltageregulator_0_input_power": "gpu_0_power",
        "node_accelerator_1_voltageregulator_0_input_power": "gpu_1_power",
        "node_accelerator_2_voltageregulator_0_input_power": "gpu_2_power",
        "node_accelerator_3_voltageregulator_0_input_power": "gpu_3_power",
    }
    nodets = pd.read_parquet(sample_path/'nodets', **parquet_args,
        columns=['timestamp', 'xname',  'row', 'col', 'chassis', 'blade', 'node', *node_mertics.keys()]
    )
    nodets = nodets.rename(columns=node_mertics)
    write_sample(nodets, output / 'nodets')


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("--input", type=Path, default="./SampleData/FrontierSample1Hr")
    parser.add_argument("--output", type=Path, default="./SampleData/FrontierSample1HrJson")
    args = parser.parse_args()
    
    process_sample(args.input, args.output)

