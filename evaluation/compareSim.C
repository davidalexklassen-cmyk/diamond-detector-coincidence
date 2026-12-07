/*
root -l 'compareSim.C("../build/runs/0wr_6MeV_pOnBi_N1e7.root", "../build/runs/0wr_6MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/0wr_8MeV_pOnBi_N1e7.root", "../build/runs/0wr_8MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/0wr_10MeV_pOnBi_N1e7.root", "../build/runs/0wr_10MeV_pOnPE_N1e7.root")'

root -l 'compareSim.C("../build/runs/7-5wr_6MeV_pOnBi_N1e7.root", "../build/runs/7-5wr_6MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/7-5wr_8MeV_pOnBi_N1e7.root", "../build/runs/7-5wr_8MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/7-5wr_10MeV_pOnBi_N1e7.root", "../build/runs/7-5wr_10MeV_pOnPE_N1e7.root")'

root -l 'compareSim.C("../build/runs/n7-5wr_6MeV_pOnBi_N1e7.root", "../build/runs/n7-5wr_6MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/n7-5wr_8MeV_pOnBi_N1e7.root", "../build/runs/n7-5wr_8MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/n7-5wr_10MeV_pOnBi_N1e7.root", "../build/runs/n7-5wr_10MeV_pOnPE_N1e7.root")'

root -l 'compareSim.C("../build/runs/15wr_6MeV_pOnBi_N1e7.root", "../build/runs/15wr_6MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/15wr_8MeV_pOnBi_N1e7.root", "../build/runs/15wr_8MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/15wr_10MeV_pOnBi_N1e7.root", "../build/runs/15wr_10MeV_pOnPE_N1e7.root")'

root -l 'compareSim.C("../build/runs/n15wr_6MeV_pOnBi_N1e7.root", "../build/runs/n15wr_6MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/n15wr_8MeV_pOnBi_N1e7.root", "../build/runs/n15wr_8MeV_pOnPE_N1e7.root")'
root -l 'compareSim.C("../build/runs/n15wr_10MeV_pOnBi_N1e7.root", "../build/runs/n15wr_10MeV_pOnPE_N1e7.root")'

*/
bool poisson = true;
TH1D* simHist[2][3][9];
int target = 0;
int layer = 1;
TCanvas* c;
TPad* plots;

double fwhmKeV = 96;
double nBeam = 7e-9 * 1500 / 1.602e-19;

void Load(int tg, const char* simFile)
{
    TTree* tree = (TTree*)TFile::Open(simFile)->Get("DetectorData");
    const char* name[2] = {"Bi", "CH2"};

    for (int lay = 1; lay <= 2; lay++)
        for (int pad = 0; pad < 9; pad++)
        {
            int channel = 100 * lay + 10 * (pad / 3) + pad % 3;
            simHist[tg][lay][pad] = new TH1D(Form("sim_%d_%d", tg, channel), Form("%s, channel %d;E [MeV];Counts", name[tg], channel), 200, 0, 11);
            simHist[tg][lay][pad]->SetLineColor(kRed);
        }

    int layer, detector;
    double trueEdep, weight;
    tree->SetBranchAddress("Layer", &layer);
    tree->SetBranchAddress("Detector", &detector);
    tree->SetBranchAddress("TrueEdep", &trueEdep);
    tree->SetBranchAddress("Weight", &weight);

    for (Long64_t i = 0; i < tree->GetEntries(); i++)
    {
        tree->GetEntry(i);
        int column = detector / 10;
        int row = detector % 10;
        simHist[tg][layer][3*column + row]->Fill(gRandom->Gaus(trueEdep, fwhmKeV / 1000 / 2.355), weight * nBeam / 1e7);
    }
}

void Show()
{
    plots->Clear();
    plots->Divide(3,3);
    for (int pad = 0; pad < 9; pad++)
    {
        plots->cd(3* (pad % 3) + 2 - pad / 3 + 1);
        gPad->SetLogy();

        TH1D* s = (TH1D*)simHist[target][layer][pad]->Clone();

        if (poisson)
        {
        for (int b = 1; b <= s->GetNbinsX(); b++)
            s->SetBinContent(b, gRandom->Poisson(s->GetBinContent(b)));
        }


        s->GetXaxis()->SetRangeUser(0, 1.1 * s->GetBinCenter(s->FindLastBinAbove(0)));
        s->SetMinimum(0.5);
        s->Draw("HIST");
    }
    c->Update();
}

void compareSim(const char* simBi, const char* simCH2)
{
    gStyle->SetOptStat(0);

    Load(0, simBi);
    Load(1, simCH2);

    c = new TCanvas("c", "Simulation", 1400, 1000);
    plots = new TPad("plots", "", 0, 0, 1, 0.94);
    plots->Draw();
    c->cd();

    TButton* b1 = new TButton("Bi", "target = 0; Show()", 0.4, 0.98, 0.5, 1);
    TButton* b2 = new TButton("CH2", "target = 1; Show()", 0.5, 0.98, 0.6, 1);
    TButton* b3 = new TButton("Layer1", "layer = 1; Show()", 0.4, 0.96, 0.5, 0.98);
    TButton* b4 = new TButton("Layer2", "layer = 2; Show()", 0.5, 0.96, 0.6, 0.98);

    b1->Draw();
    b2->Draw();
    b3->Draw();
    b4->Draw();
    Show();
}