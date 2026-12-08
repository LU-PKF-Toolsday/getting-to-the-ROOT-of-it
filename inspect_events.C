
#include <TFile.h>
#include <TTree.h>
#include <TTreeReader.h>
#include <TTreeReaderArray.h>
#include <TTreeReaderValue.h>
#include <TH1F.h>
#include <Math/Vector4D.h>

#include <fstream>
#include <iostream>

void inspect_events(const char* filename = "../data/toy_heterogeneous_events_10k.root") {
    TFile file(filename, "READ");
    if (file.IsZombie() || !file.Get<TTree>("Events")) {
        std::cerr << "Cannot open Events tree\n";
        return;
    }

    TTreeReader reader("Events", &file);
    TTreeReaderValue<Long64_t> id(reader, "event_id");

    TTreeReaderArray<float> muons(reader, "muons_pt");
    TTreeReaderArray<float> eta(reader, "muons_eta");
    TTreeReaderArray<float> phi(reader, "muons_phi");
    TTreeReaderArray<int> charge(reader, "muons_charge");

    TTreeReaderArray<float> photons(reader, "photons_pt");
    TTreeReaderArray<float> jets(reader, "jets_pt");
    TTreeReaderArray<float> tracks(reader, "tracks_pt");

    // Create output ROOT file, tree and histogram
    TFile output("../data/events_with_mass.root", "RECREATE");
    TTree newTree("Dimuons", "Dimuon invariant masses");

    Long64_t event_id;
    float dimuon_mass;

    newTree.Branch("event_id", &event_id, "event_id/L");
    newTree.Branch("dimuon_mass", &dimuon_mass, "dimuon_mass/F");

    TH1F hMass("hMass", "Dimuon mass;Mass [GeV];Events",
               100, 0, 100);

    std::ofstream out("../data/event_summary.csv");
    out << "event_id,n_muons,n_photons,n_jets,n_tracks\n";

    int shown = 0;
    while (reader.Next()) {
        event_id = *id;
        dimuon_mass = -1.0f;

        // Find leading positive and negative muons
        int pos = -1, neg = -1;

        for (int i = 0; i < (int)muons.GetSize(); ++i) {
            if (charge[i] > 0 &&
                (pos == -1 || muons[i] > muons[pos]))
                pos = i;

            if (charge[i] < 0 &&
                (neg == -1 || muons[i] > muons[neg]))
                neg = i;
        }

        // Calculate mass if an opposite-sign pair exists
        if (pos != -1 && neg != -1) {
            constexpr double mMuon = 0.105658; // GeV

            ROOT::Math::PtEtaPhiMVector mu1(
                muons[pos], eta[pos], phi[pos], mMuon);
            ROOT::Math::PtEtaPhiMVector mu2(
                muons[neg], eta[neg], phi[neg], mMuon);

            dimuon_mass = (mu1 + mu2).M();
            hMass.Fill(dimuon_mass);
        }

        // Save one entry per event
        newTree.Fill();

        out << *id << ',' << muons.GetSize() << ','
            << photons.GetSize() << ',' << jets.GetSize() << ','
            << tracks.GetSize() << '\n';

        if (shown++ < 5) {
            std::cout << "Event " << *id << ": "
                      << muons.GetSize() << " muons, "
                      << "dimuon mass = " << dimuon_mass
                      << " GeV\n";
        }
    }

    // Save tree and histogram
    output.cd();
    newTree.Write();
    hMass.Write();
    output.Close();

    std::cout << "Saved event_summary.csv and events_with_mass.root\n";
}

