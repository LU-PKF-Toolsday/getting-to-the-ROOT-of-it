# Minimal Linux example: compile a ROOT dictionary and standalone executable.
CXX := $(shell root-config --cxx)
CXXFLAGS := $(shell root-config --cflags)
ROOTLIBS := $(shell root-config --libs)

all: custom_class libCustomClass.so

# ROOT needs a dictionary to save and read a custom C++ class.
DimuonCandidateDict.cxx: DimuonCandidate.h LinkDef.h
	rootcling -f $@ -s libDimuonCandidate.so -c DimuonCandidate.h LinkDef.h

libDimuonCandidate.so: DimuonCandidate.cxx DimuonCandidateDict.cxx DimuonCandidate.h
	$(CXX) $(CXXFLAGS) -fPIC -shared DimuonCandidate.cxx DimuonCandidateDict.cxx -o $@ $(ROOTLIBS)

custom_class: main.cpp custom_class.C DimuonCandidate.h libDimuonCandidate.so
	$(CXX) $(CXXFLAGS) main.cpp -L. -lDimuonCandidate $(ROOTLIBS) -Wl,-rpath,'$$ORIGIN' -o $@
	
libCustomClass.so: custom_class.C DimuonCandidate.h libDimuonCandidate.so
	$(CXX) $(CXXFLAGS) -fPIC -shared custom_class.C -L. -lDimuonCandidate $(ROOTLIBS) -Wl,-rpath,'$$ORIGIN' -o $@

clean:
	rm -f custom_class libDimuonCandidate.so DimuonCandidateDict.cxx DimuonCandidateDict.h *Dict_rdict.pcm *Dict.rootmap libDimuonCandidate_rdict.pcm libCustomClass.so

.PHONY: all clean
