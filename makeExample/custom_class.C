#include "DimuonCandidate.h"

#include <TFile.h>
#include <TH1F.h>
#include <TTree.h>
#include <TTreeReader.h>
#include <TTreeReaderArray.h>
#include <TTreeReaderValue.h>

#include <fstream>
#include <iostream>

void custom_class(const char* filename = "../../data/toy_heterogeneous_events_10k.root") {
    TFile input(filename, "READ");
    if (input.IsZombie() || !input.Get<TTree>("Events")) {
        std::cerr << "Cannot open the Events tree in " << filename << '\n';
        return;
    }

    TTreeReader reader("Events", &input);
    TTreeReaderValue<Long64_t> id(reader, "event_id");
    TTreeReaderArray<float> muons(reader, "muons_pt");
    TTreeReaderArray<float> eta(reader, "muons_eta");
    TTreeReaderArray<float> phi(reader, "muons_phi");
    TTreeReaderArray<int> charge(reader, "muons_charge");
    TTreeReaderArray<float> photons(reader, "photons_pt");
    TTreeReaderArray<float> jets(reader, "jets_pt");
    TTreeReaderArray<float> tracks(reader, "tracks_pt");

    TFile output("../../data/events_with_customClass.root", "RECREATE");
    if (output.IsZombie()) {
        std::cerr << "Cannot create output ROOT file\n";
        return;
    }
    TTree tree("Dimuons", "Dimuon candidates");
    Long64_t event_id = 0;
    float dimuon_mass = -1.f;
    DimuonCandidate candidate;
    tree.Branch("event_id", &event_id);
    tree.Branch("dimuon_mass", &dimuon_mass);
    tree.Branch("candidate", &candidate);  // Custom C++ object branch

    TH1F hist("hMass", "Dimuon invariant mass;Mass [GeV];Events", 100, 0, 100);

    int shown = 0;
    while (reader.Next()) {
        event_id = *id;
        dimuon_mass = -1.f;
        candidate.Reset();

        // Find highest-pT positive and highest-pT negative muons.
        int pos = -1, neg = -1;
        for (int i = 0; i < (int)muons.GetSize(); ++i) {
            if (charge[i] > 0 && (pos < 0 || muons[i] > muons[pos])) pos = i;
            if (charge[i] < 0 && (neg < 0 || muons[i] > muons[neg])) neg = i;
        }

        if (pos >= 0 && neg >= 0) {
            constexpr double mMuon = 0.105658; // GeV
            ROOT::Math::PtEtaPhiMVector mu1(
                muons[pos], eta[pos], phi[pos], mMuon);
            ROOT::Math::PtEtaPhiMVector mu2(
                muons[neg], eta[neg], phi[neg], mMuon);

            candidate.positiveIndex = pos;
            candidate.negativeIndex = neg;
            candidate.p4 = mu1 + mu2;
            candidate.mass = candidate.p4.M();
            candidate.daughterPt = {muons[pos], muons[neg]};

            dimuon_mass = candidate.mass;
            hist.Fill(dimuon_mass);
        }
        tree.Fill();

        if (shown++ < 5) {
            std::cout << "Event " << event_id << ": " << muons.GetSize()
                      << " muons, mass = " << dimuon_mass << " GeV\n";
        }
    }

    output.cd();
    tree.Write();
    hist.Write();
    output.Close();
    std::cout << "Saved ../../data/events_with_customClass.root\n";
}
