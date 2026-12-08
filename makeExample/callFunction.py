import ROOT

# Tell ROOT about the C++ function
ROOT.gInterpreter.Declare("""
    void custom_class(const char* filename);
""")


# Load the compiled libraries
ROOT.gSystem.Load("./libDimuonCandidate.so")
ROOT.gSystem.Load("./libCustomClass.so")

# Call the compiled function
ROOT.custom_class("../../data/toy_heterogeneous_events_10k.root")
