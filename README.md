# Game Project

This project is a game.



## Installation

Instructions on cloning this repo.

### Cloning repo

Get the latest stable version with:
```bash
git clone https://gitlab.insa-rennes.fr/enaigre/game_project.git
```
Then move to the subfolder game_project.
```bash
cd ./game_project/
```

### Building & compiling

To build and run this project do:
```bash
make
```
Followed by:
```bash
./build/main
```

### Examples

To build and run the examples do:
```bash
./build/main_example
./build/main_example2
./build/main_example3
./build/main_example4
./build/main_example5
```




## Contributing

This section is written at destination of developpers.
We recommend you to work on a feature on a seperate branch 
you'll create after cloning the dev branch.

### Cloning the repository

To clone the dev branch you might want to do:
```bash
git clone -b dev https://gitlab.insa-rennes.fr/enaigre/game_project.git
```
Move to the subfolder:
```bash
cd ./game_project/
```

### Building & compiling

To build and run this project type:
```bash
make
```
Followed with:
```bash
./main
```

### Cleaning the folder

For developpers, to clean the folder (from executables only) you can run
```bash
make clean
```

To clean the folder from .o, .d and .~ files, run :
```bash
make clean
```
Check out the Makefile for more info on how it works.

### Documentation

To rebuild documentation, run in the terminal the command line:
```bash
doxygen
```
You'll find the documentation generated under the "doc" folder.

### Contribute

You can now make your own branch from dev and work on it until merging with:
```bash
git checkout -b <new-branch-name>
```

To push back your changes to the repo on a specific branch use this command:
```bash
git push -u origin <branch-name>
```
Before doing so don't forget to clean the project and empty the doc folder.


### Authors

Dinesh, Eliott P., Julien, Eliott N.

@free license (for now)
