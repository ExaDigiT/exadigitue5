This SourceREADME.txt concerns the structure of source files and their hierarchy.

The structure of 
./Source/exadigitUE5/
replicates the structure of
./Content/	
where to former is any source code, relating to the Unreal Engine specific Blueprint and .uasset files.
Additional Source code is added where needed.

To add a cpp class for an actor:
In general Blueprints are created for each Actor in the project, in ./Content/.
If functionality needs to be implemented in C++, an according Class is created
in the equivalent hierarchy in the ./Source/exadigitUE5 folder replicating the hierarchiy,
implementing the required functionality.
The blueprint is then set to use this implementation as a base class, instead of e.g. AActor.
This is done by opening the Class Settings of the Blueprint and setting the Parent Class to the newly created C++ Class.
After compling the source and the blueprint further functionality can be implemented in either blueprint or C++ and used within the project.

