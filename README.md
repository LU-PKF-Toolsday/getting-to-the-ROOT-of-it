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



