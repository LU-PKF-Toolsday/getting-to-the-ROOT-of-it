// A normal C++ executable needs main(); a ROOT macro does not.
#include "inspect_events.C"

int main(int argc, char** argv) {
    inspect_events(argc > 1 ? argv[1] : "../data/toy_heterogeneous_events_10k.root");
    return 0;
}
