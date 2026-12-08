# Demystifying ROOT

Here's the [presentation](https://lunduniversityo365-my.sharepoint.com/:p:/g/personal/na3221su_lu_se/cQqjH81o4jchQbaipV_HOPXpEgUD-YwIabs3EUq1S0EERDzPGg).


Create a fresh directory, clone this repository and create a separate directory for data.
 
In a terminal, do
 
 
 ```bash
mkdir demyRoot

cd demyRoot

mkdir data

git clone https://github.com/LU-PKF-Toolsday/getting-to-the-ROOT-of-it.git
```


Keep all the data files in this `data` directory

## Storage demo

Download [toy_heterogeneous_events_10k.root](https://lunduniversityo365-my.sharepoint.com/:u:/r/personal/na3221su_lu_se/_layouts/15/onedrive.aspx?id=%2Fpersonal%2Fna3221su%5Flu%5Fse%2FDocuments%2FdemyRoot%2Ftoy%5Fheterogeneous%5Fevents%5F10k%2Eroot&parent=%2Fpersonal%2Fna3221su%5Flu%5Fse%2FDocuments%2FdemyRoot&share=cQr3pq4fX3RgSJHKm3RGhHPjEgUDdTfhTS5s%5FlQqkDduk0An5Q) in the `data` directory (~12 MB)

Make sure that ROOT and python are installed or the right environment is activated.

### 1. Explore in ROOT

```bash
root -l data/toy_heterogeneous_events_10k.root
```

At the ROOT prompt (`root [1]`) :

```cpp
.ls

Events->Print()

Events->Scan("event_id:n_vertices")

new TBrowser()
```

### 2. Explore in Python

Open another terminal and activate the correct environment, then go to the `demyRoot` directory.

```bash
jupyter notebook getting-to-the-ROOT-of-it/handle_events.ipynb
```

You may need to copy the server URL and open it with a web browser or VSCode


### 3. Run C++ as a ROOT macro

#### Interpreted

```bash
cd getting-to-the-ROOT-of-it

root -l inspect_events.C
```

-  Cling, ROOT's C++ interpreter, runs the code on the fly. Nothing is saved to disk
-  can skip some #include lines and rely on ROOT's automatic header loading
-  no wait for compilation -> good for quick tests, plotting, and exploring, but slower at runtime, bad for big event loops

#### Compiled

```bash
root -l inspect_events.C+
```

-  automatic compiler ACLiC compiles the macro with the system C++ compiler
-  builds a shared library (`inspect_events_C.so`) next to the macro, then loads and runs it
-  runs much faster, good for loops over millions of events, must include all headers explicitly, for example `#include "TFile.h"` and `#include "TTree.h"`


### 4. Compile and run the same code as a standalone application

```bash
g++ main.cpp -o inspect_events $(root-config --cflags --libs)

./inspect_events
```

-  main.cpp contains the conventional C++ main() entry point and includes the same function as the ROOT macro
-  root-config tells the C++ compiler where to find ROOT's headers, which libraries to link against, and which compilation settings to use
-  builds a normal executable, with no ROOT prompt needed, best for batch jobs and larger projects (usually with CMake)


### 5. Create a custom C++ class and store it in a ROOT file

#### use `make` to automate compilation and allow calling compiled C++ from Python

This is a simple **Linux-only** follow-up to the previous exercise. The Makefile targets Linux (`.so` and `$ORIGIN` RPATH). macOS uses `.dylib`/`@loader_path`. The library name and linker flags for macOS needs to be adapted. 


It adds a `DimuonCandidate` object branch containing a `ROOT::Math::PtEtaPhiMVector`, two selected muon indices, the invariant mass, and a `std::vector<float>` of the selected muon transverse momenta.


```bash
cd makeExample

make

./custom_class
```

The program writes:

-  `../../data/events_with_customClass.root` containing a `Dimuons` tree with scalar `event_id`, scalar `dimuon_mass`, and custom `candidate` class branch, plus histogram `hMass`.


#### Inspect the custom branch

```bash
root -l
```

Then, inside ROOT:

```cpp

gSystem->Load("./libDimuonCandidate.so");

TFile *f = TFile::Open("../../data/events_with_customClass.root");

new TBrowser()
```

#### Call the compiled function from Python

```bash

python callFunction.py

```

#### Useful Make commands

```bash
make             # Build the dictionary library and executable
make clean       # Remove generated build outputs
make -n          # Show the build commands without running them
```


