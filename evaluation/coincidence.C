bool poisson = false;

double Smear(double trueEdep, double fwhmKeV)
{
    return gRandom->Gaus(trueEdep, fwhmKeV / 1000 / 2.355);
}

void coincidence(int E, double fwhmKeV)
{
    gStyle->SetOptStat(0);
    const char* tags[5] = {"n15", "n7-5", "0", "7-5", "15"};

    const double nBeam = 5e-09 * 1500. / 1.602e-19;

    TH2D* h = new TH2D("h", Form("pp coincidence, CH_{2}, %d MeV, FWHM = %g keV;E_{1} [MeV];E_{2} [MeV]", E, fwhmKeV), 220, 0, 11, 220, 0, 11);

    for (int r = 0; r < 5; r++)
    {
        TTree* t = (TTree*)TFile::Open(Form("../build/runs/%swr_%dMeV_pOnPE_N1e7.root", tags[r], E))->Get("DetectorData");

        int evt, layer, detector;
        double trueEdep, weight;

        t->SetBranchAddress("EventID", &evt);
        t->SetBranchAddress("Layer", &layer);
        t->SetBranchAddress("Detector", &detector);
        t->SetBranchAddress("TrueEdep", &trueEdep);
        t->SetBranchAddress("Weight", &weight);

        int lastEvt = -1, lastLayer = 0, lastdet = -1;
        double lastE = 0;

        for (Long64_t i = 0; i < t->GetEntries(); i++)
        {
            t->GetEntry(i);
            double e = Smear(trueEdep, fwhmKeV);

            if (evt == lastEvt && layer != lastLayer && (detector == 4) && (lastdet == 4))
            {
                if (layer == 2) h->Fill(lastE, e, weight * nBeam / 1e7);
                else h->Fill(e, lastE, weight * nBeam / 1e7);
            }
            lastEvt = evt;
            lastLayer = layer;
            lastE = e;
            lastdet = detector;
        }
    }

    if (poisson)
    {
        for (int bx = 1; bx <= h->GetNbinsX(); bx++)
            for (int by = 1; by <= h->GetNbinsY(); by++)
                h->SetBinContent(bx, by, gRandom->Poisson(h->GetBinContent(bx, by)));
        h->SetMinimum(0.5);
    }

    TH1D* px = h->ProjectionX();
    TH1D* py = h->ProjectionY();
    double eMax = 1.1 * max(px->GetBinCenter(px->FindLastBinAbove(0)), py->GetBinCenter(py->FindLastBinAbove(0)));
    h->GetXaxis()->SetRangeUser(0, eMax);
    h->GetYaxis()->SetRangeUser(0, eMax);

    TCanvas* c = new TCanvas("c", "coincidence matrix", 800, 700);
    c->SetLogz();
    h->Draw("COLZ");
}