// A normal C++ executable needs main(); a ROOT macro does not.
#include "custom_class.C"

int main(int argc, char** argv) {
    custom_class(argc > 1 ? argv[1] : "../../data/toy_heterogeneous_events_10k.root");
    return 0;
}
