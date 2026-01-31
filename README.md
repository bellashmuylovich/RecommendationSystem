# Movie Recommender System (C++)

## Overview 
This project implements a modular movie recommender system,
supporting both **content-based recommendation** and **collaborative
filtering**.

## Project Structure

``` text
.
├── Makefile
├── CMakeLists.txt
├── README.md
├── demo/
│   ├── RecommenderSystemLoader_input.txt   # Movie + features input
│   └── RSUsersLoader_input.txt             # Users + ratings input
└── src/
    ├── Movie.cpp / Movie.h                          # Movie implementation and mapping helper functions
    ├── RSUser.cpp / RSUser.h                        # User implementation
    ├── RecommenderSystem.cpp / RecommenderSystem.h  # Core recommendation engine
    ├── RecommenderSystemLoader.cpp / .h             # Movie & feature loader
    ├── RSUsersLoader.cpp / .h                       # User & ratings loader
    └── main.cpp                                     # Interactive demo CLI
```

## Building with Makefile

### Requirements

-   C++17 compatible compiler (GCC / Clang / MinGW)
-   make
-   Linux / macOS / Windows (via MinGW, MSYS2, or WSL)

### Build Commands
From the project root:

```bash
make
```

The executable will be created as:
./rs_demo
(On Windows PowerShell: .\rs_demo.exe)

### Run
```bash
./rs_demo demo/RSUsersLoader_input.txt demo/RecommenderSystemLoader_input.txt
```

## Building with CMake 

### Requirements

-   CMake ≥ 3.16
-   A C++17-compatible compiler

### Build Commands
From the project root:

```bash
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
```

### Run
```bash
./build/rs_demo demo/RSUsersLoader_input.txt demo/RecommenderSystemLoader_input.txt
```

## Usage

After launching the executable, an interactive menu is shown:

```bash
Choose operation:
1. predict
2. recommend_by_cf
3. recommend_by_content
Q. quit
```

### Operations

**Predict rating**

    Enter <username> <movie_name> <year> <k>

**Collaborative filtering recommendation**

    Enter <username> <k>

**Content-based recommendation**

    Enter <username>

Enter `Q` to quit.

## Input Format

### Movies / Feature File

Each line describes a movie and its feature vector:

    MovieName-Year f1 f2 f3 ...

Example:

    Matrix-1999 1 0 0.5 0.2

### Users File

The first line lists movies; following lines contain ratings or `NA`:

    UserName rating rating NA rating ...

`NA` represents an unrated movie.

## Demo

Example run:

```bash
./rs_demo demo/RSUsersLoader_input.txt demo/RecommenderSystemLoader_input.txt
```

Then choose an operation and provide requested inputs.

---
Developed by Bella Shmuylovich as part of an academic project.
