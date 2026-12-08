# Demystifying ROOT

Here's the [presentation]().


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




