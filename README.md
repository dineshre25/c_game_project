# Awesome Game Project


This project is a game.


## Installation
Instructions on cloning this repo.
### For casual users
Get the latest stable version with:
```bash
git clone https://gitlab.insa-rennes.fr/enaigre/game_project.git
```
Move to the subfolder.
```bash
cd ../awesome_game_project/
```
Check Building & compiling section.

### For developpers
We recommend you to work on a seperate branch you'll create after cloning the dev branch.
To clone the dev branch you might want to use:
```bash
git clone -b dev https://gitlab.insa-rennes.fr/enaigre/game_project.git
```
Move to the subfolder.
```bash
cd ../game_project/
```
You can now make your own branch from dev and work on it until merging with:
```bash
git checkout -b <new-branch-name>
```
See "Building & compiling" section to learn more on how to launch this project.
Also check out section "Committing" to learn how to push your changes back to the repo.

## Building & compiling
To build and run this project type:
```bash
make
```
Followed with:
```bash
./main
```


## Additionally
### Cleaning the folder
For developpers, to clean the folder (from executables only) you can run
```bash
make clean_ex
```

To clean the folder from .o, .d and .~ files, run :
```bash
make clean
```
Check the Makefile for more info on how it works.

### Documentation
To rebuild documentation, run in the terminal the command line:
```bash
doxygen
```
You'll find the documentation under the "doc" folder.

### Committing
To push back to repo on a specific branch use this command:
```bash
git push -u origin <branch-name>
```
Before doing so don't forget to clean the project and empty the doc folder.


## Authors
 by Dinesh, Eliott P., Julien, Eliott N.
