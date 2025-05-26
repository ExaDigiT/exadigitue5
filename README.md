# exadigitUE5

## Exascale Digital Twin using Unreal Engine 5 - Project Description
This project provides the AR/VR interface to ORNL's exascale digital twin.
The main functionality is implemented using Unreal Engine 5.1 for Desktop or
Microsoft Hololens2 based visualization and interaction with the system.
The digital twin provides data ingestion from telemetry, as well as triggering
and interacting with simulations developed for the wider ExaDigiT project at
ORNL, as well as for the LUMI system at CSC and other CrayEX Supercomputers.
For the overarching project, see ExaDigiT at https://exadigit.github.io,
with the code repositories at https://code.ornl.gov/exadigit.

## Setup:
```
git clone --recurse-submodules git@code.ornl.gov:exadigit/exadigitue5.git
```
or
```
git clone --recurse-submodules https://code.ornl.gov/exadigit/exadigitue5.git
```
Get Unreal Engine 5.1 from the EpicGames Installer or
https://github.com/EpicGames/UnrealEngine/tree/5.1 (You need to be part of the EpicGames Organization to see the repo.)

For UEFMI, which is a plugin to the project follow the installation guide at
https://github.com/ORNL-Modelica/UnrealEngine-FMIPlugin
Especially its contained submodules and fmikit setup! (See README.md#Installation of the project.)

## Running
To setup the sample data run `ExternalResources/process_sample.py` (you may need to pip install pandas and pyarrow)

To use telemetry service, either implement your centers api calls or use the internal services.
If you have internal access, point the APIURL to the correct location/URLs for the api calls already implemented.
(This is not available to the public, sorry. If you know that you have internal acces, see internal documentation.). 

Use the "O" key to switch between the Sample and Telmetry data sources, and the "8" key to move the timestamp forward.

## Comments:

Setup as recommended for git projects using lfs
with configured .gitignore and .gitattributes files.

## Authors:

Many thanks to the contributors of exadigitUE5.  
The full list of contributors and organizations involved are found in CONTRIBUTORS.txt.  
The initial project for exadigitUE5 was created by Matthias Matierth, (maiterthm@ornl.gov).  

## Citation

If you use ExaDigiT or exadigitUE5 in your research, please cite our work:

    @inproceedings{exadigitUE5,
        author={Maiterth, Matthias and Brewer, Wes and De Wet, Dane and Greenwood, Scott and Kumar, Vineet and Hines, Jesse and Bouknight, Sedrick and Wang, Zhe and Dykes, Tim and Wang, Feiyi},
        booktitle={2024 IEEE Visualization and Visual Analytics (VIS)}, 
        title={Visualizing an Exascale Data Center Digital Twin: Considerations, Challenges and Opportunities}, 
        year={2024},
        pages={21-25},
        addreess={St. Pete Beach, FL},
        publisher={IEEE},
        doi={10.1109/VIS55277.2024.00012}
    }

    @inproceedings{exadigit,
      title={A Digital Twin Framework for Liquid-cooled Supercomputers as Demonstrated at Exascale}, 
      author={Brewer, Wesley and Maiterth, Matthias and Kumar, Vineet and Wojda, Rafal and Bouknight, Sedrick and Hines, Jesse and Shin, Woong and Greenwood, Scott and Grant, David and Williams, Wesley and Wang, Feiyi},
      booktitle={SC24: International Conference for High Performance Computing, Networking, Storage and Analysis}, 
      pages={1--18},
      year={2024},
      publisher={IEEE},
      doi={10.1109/SC41406.2024.00029}
    }

Thank you for your support!

## License:

exadigitUE5 is distributed under the terms of both the MIT license and the Apache License (Version 2.0).  
Users may choose either license, at their option.  

All new contributions must be made under both the MIT and Apache-2.0 licenses.  
See LICENSE-MIT, LICENSE-APACHE, COPYRIGHT, NOTICE, and CONTRIBUTORS.txt for details.  

SPDX-License-Identifier: (Apache-2.0 OR MIT)  
