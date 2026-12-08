#ifndef DIMUON_CANDIDATE_H
#define DIMUON_CANDIDATE_H

#include <Rtypes.h>
#include <Math/Vector4D.h>
#include <vector>

// One C++ object containing a four-vector and variable-length data.
class DimuonCandidate {
public:
    int positiveIndex = -1;
    int negativeIndex = -1;
    float mass = -1.f;
    ROOT::Math::PtEtaPhiMVector p4;
    std::vector<float> daughterPt;

    void Reset() {
        positiveIndex = negativeIndex = -1;
        mass = -1.f;
        p4.SetPxPyPzE(0, 0, 0, 0);
        daughterPt.clear();
    }

    ClassDef(DimuonCandidate, 1);
};

#endif
