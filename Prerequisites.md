# Prerequisites

Before getting to the ROOT of things, make sure your system is ready!

## 1. Get a reasonably recent version of ROOT (≥ 6.34)

I used **ROOT 6.34.04** for all the activities for this session.

You can find installation instructions on the [official ROOT website](https://root.cern.ch/install/).

### Operating system

**Linux is strongly recommended**, and macOS should be ok as well (not sure yet if all the stuff that I want to demonstrate could be run on macOS, I'll try to confirm soon).


## 2. C++ compiler and build tools

Make sure you have:

- A C++ compiler supporting **C++17** (GCC or Clang)
- GNU Make (`make`)
- A working terminal and basic familiarity with shell commands

We will compile ROOT-based C++ programs directly from the command line and automate compilation using Makefiles.

Check your installation:

```bash
g++ --version
make --version
```
For g++, minimum required: **GCC 9**, preferred: **GCC 11 or newer**.

For GNU Make, minimum required:	**4.0**, preferred:	**4.3 or newer**.

## 3. Python and Jupyter Notebook

You will need a Python 3 environment with the following packages:

- `numpy`
- `pandas`
- `matplotlib`
- `h5py`
- `notebook`

We will use these packages to explore PyROOT and compare ROOT's data storage capabilities with other formats, including HDF5, CSV, JSON, and optionally Python pickle.

**Important:** Your Python environment must be compatible with your ROOT installation so that `import ROOT` works.

If you already have ROOT installed and properly configured, you do not need to reinstall it.

## 4. Recommended installation: Miniconda

We recommend using **Miniconda**, a lightweight Python distribution that provides the Conda package and environment manager.

This allows us to install ROOT, Python, and the required dependencies in a dedicated environment.

### Step 1: Install Miniconda

Download the appropriate Miniconda installer for your operating system from:

https://www.anaconda.com/docs/getting-started/miniconda/install

Choose the Linux or macOS installer matching your system architecture (x86_64 or ARM64).

Follow the installation instructions and open a new terminal afterward.

Verify the installation:

```bash
conda --version
```

### Step 2: Create the exercise environment

We will install ROOT and the Python dependencies from `conda-forge`.

```bash
conda create -n demystifying-root -c conda-forge \
    --override-channels \
    "root>=6.34" python numpy pandas matplotlib \
    h5py notebook make cxx-compiler
```

This may take a few minutes, depending on your system.

### Step 3: Activate the environment

```bash
conda activate demystifying-root
```

You should now see `(demystifying-root)` at the beginning of your terminal prompt.

**Note:** Remember to activate this environment whenever you work through the exercises.


## 5. Verify your setup

Make sure the following commands work.

**ROOT executable:**

```bash
root --version
```

**ROOT configuration and compilation flags:**

```bash
root-config --version
root-config --cflags
root-config --libs
```

**PyROOT:**

```bash
python -c "import ROOT; print(ROOT.gROOT.GetVersion())"
```

**Jupyter:**

```bash
jupyter notebook
```

Inside a Python notebook, try:

```python
import ROOT
print(ROOT.gROOT.GetVersion())
```

If everything works, you are ready!

This is NOT a ROOT tutorial. However, no prior experience with ROOT is assumed, but some familiarity with it and **Python, C++, and the command line** will be very helpful.

### Using a remote cluster or HEP computing environment

If you plan to follow this on a remote computing cluster, such as **LUNARC (cosmos)**, or on one of the **HEP computing machines**, chances are that ROOT, Python, and the required packages are already installed or can be made available through environment modules (`module load`) or **CVMFS**.

In such cases, you may not need to install anything yourself.

Feel free to contact me at **nairit.sur@fysik.lu.se** beforehand if you would like help checking or setting up your environment, so that everything is ready before we begin.


### Known issues 

You may have to chane the following in your `.rootrc` file.

```bash
Browser.Name:      TRootBrowser
```

If text renders incorrectly in `TBRowser`, try 

```bash
fc-cache -fr
fc-match sans
fc-match helvetica
```
while inside the environment



