/*
root -l 'rows.C(5, 6, "../../run/0wr_6MeV_pOnPE_N1e7.root")'
root -l 'rows.C(7, 8, "../../run/0wr_8MeV_pOnPE_N1e7.root")'
root -l 'rows.C(8, 10, "../../run/0wr_10MeV_pOnPE_N1e7.root")'
*/

TH2D* Simulation(const char* file, const char* name, const char* title)
{
    TH2D* h = new TH2D(name, title, 3, -0.5, 2.5, 3, -0.5, 2.5);
    TTree* t = (TTree*)TFile::Open(file)->Get("DetectorData");
    int ev, lay, det, cur = -1, r[3];
    double e, w;
    t->SetBranchAddress("EventID", &ev);
    bool old = !t->GetBranch("Layer");
    t->SetBranchAddress(old ? "Array" : "Layer", &lay);
    t->SetBranchAddress("Detector", &det);
    t->SetBranchAddress("Edep", &e);
    t->SetBranchAddress("Weight", &w);
    for (Long64_t i = 0; i < t->GetEntries(); i++)
    {
        t->GetEntry(i);
        if (old) det = (det % 3) * 10 + det / 3;
        if (ev != cur) { cur = ev; r[1] = r[2] = -1; }
        if (e < 1 || 100 * lay + det == 100 || det == 22) continue;
        r[lay] = det % 10;
        if (r[1] >= 0 && r[2] >= 0) { h->Fill(r[1], r[2], w); r[1] = r[2] = -9; }
    }
    h->Scale(1 / h->Integral());
    return h;
}

void rows(int run, int E, const char* fileD0)
{
    gStyle->SetOptStat(0);
    gStyle->SetPaintTextFormat(".2f");
    gStyle->SetMarkerSize(2);

    TH2D* he = new TH2D("he", Form("experiment, %d MeV;row L;row R", E), 3, -0.5, 2.5, 3, -0.5, 2.5);
    TH2* m = (TH2*)TFile::Open(Form("../../histos/run_%04d_histo.root", run))->Get("LISA/Stats/DiamondCoincidences/h2_diamond_coincidence");
    for (int i = 1; i <= m->GetNbinsX(); i++)
        for (int j = 1; j <= m->GetNbinsY(); j++)
        {
            int a = atoi(m->GetXaxis()->GetBinLabel(i)), b = atoi(m->GetYaxis()->GetBinLabel(j));
            if (a < 200 && b >= 200) he->Fill(a % 10, b % 10, m->GetBinContent(i, j));
        }
    he->Scale(1 / he->Integral());

    TH2D* h0 = Simulation(fileD0, "h0", "simulation, d = 0;row L;row R");
    TH2D* h5 = Simulation(Form("../../build/runs/0wr_%dMeV_pOnPE_N1e7.root", E), "h5", "simulation, d = 5.15 mm;row L;row R");

    TCanvas* c = new TCanvas("c", "row matrices", 1500, 450);
    c->Divide(3, 1);
    TH2D* h[3] = {he, h0, h5};
    for (int i = 0; i < 3; i++)
    {
        c->cd(i + 1);
        gPad->SetRightMargin(0.13);
        h[i]->SetMinimum(0);
        h[i]->SetMaximum(1);
        h[i]->Draw("COLZ TEXT");
    }
    c->SaveAs(Form("rows_%dMeV.pdf", E));
    c->SaveAs(Form("rows_%dMeV.png", E));
}
