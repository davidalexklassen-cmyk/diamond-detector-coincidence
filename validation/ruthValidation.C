// root -l -b -q 'ruthValidation.C("../build/runs/0wr_8MeV_pOnBi_N1e7.root", 83, 208.98, 0.5, 208.98)'    Bi target
// root -l -b -q 'ruthValidation.C("../build/runs/0wr_8MeV_pOnPE_N1e7.root", 6, 12.011, 0.46, 14.027)'    C in CH2

double RutherfordLab(double th, double E, double Z, double A)
{
    double r = sqrt(1 - pow(sin(th) / A, 2));
    return 10 * pow(Z * 1.44 / (4 * E), 2) * 4 / pow(sin(th), 4) * pow(cos(th) + r, 2) / r; // mb/sr
}

void ruthValidation(const char* file, int Z, double mass, double mgcm2, double molar)
{
    double A = mass / 1.00728;
    double nt = mgcm2 * 1e-3 / molar * 6.02214e23 * 1e-27; // nuclei per mb
    TTree* t = (TTree*)TFile::Open(file)->Get("DetectorData");

    for (int arm = 1; arm <= 2; arm++)
    {
        t->Draw("Weight:EVertex", Form("Layer == %d && Z == %d", arm, Z), "goff");
        double sumW = 0;
        for (int i = 0; i < t->GetSelectedRows(); i++) sumW += t->GetV1()[i];
        double E = TMath::Mean(t->GetSelectedRows(), t->GetV2());

        double R = (arm == 1) ? 265 : 225; // mm
        double angle = ((arm == 1) ? -45 : 45) * TMath::DegToRad();

        double expected = 0;
        for (int pad = 0; pad < 9; pad++)
        {
            TVector3 P(R * sin(angle) + (pad % 3 - 1) * 6.1 * cos(angle), (pad / 3 - 1) * 6.1, -R * cos(angle) + (pad % 3 - 1) * 6.1 * sin(angle));
            double dOmega = 4.3 * 4.3 * R / pow(P.Mag(), 3);
            expected += nt * RutherfordLab(P.Angle(TVector3(0, 0, -1)), E, Z, A) * dOmega;
        }

        printf("Z = %d, arm %d: simulated / expected = %.4f\n", Z, arm, sumW / 1e7 / expected);
    }
}