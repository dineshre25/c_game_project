# Awesome Game Project


This project is a game.


## Installation
Instructions on cloning this repo.
### For casual users
Get the latest stable version with:
```bash
git clone https://gitlab.insa-rennes.fr/enaigre/awesome_game_project.git
```


### For developpers
We recommend you to work on a seperate branch you'll create after cloning the dev branch.
To clone the dev branch you might want to use:
```bash
git clone -b dev https://gitlab.insa-rennes.fr/enaigre/awesome_game_project.git
```
You can then make your own branch from dev and work on it until merging with:
```bash
git checkout -b <branche-name>
```
To push back to repo:
```bash
git push -u origin <branch>
```

## Building & compiling
To build and run this project run:
```bash
make
```

To clean the folder from executables only you can run

```bash
make clean_ex
```

To clean the folder from *.o, *.d and *.~ run :
```bash
make clean
```

## Run
Type in the project folder:

```bash
./main
```


## Documentation
To rebuild documentation, run in the terminal the command line:
```bash
doxygen
```
You'll find the documentation built under the doc folder.



## Authors
 by Dinesh, Eliott P., Julien, Eliott N.
