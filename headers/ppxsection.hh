#ifndef PPXSECTION_HH
#define PPXSECTION_HH

#include <string>
#include <vector>
#include "CLHEP/Units/PhysicalConstants.h"
#include "CLHEP/Units/SystemOfUnits.h"
#include "CLHEP/Random/RandomEngine.h"
#include "ppkinematics.hh"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <map>

class PPxsection
{
    public:
        PPxsection(const std::string& tableFile, double thetaMin_CM);

        double Diffxs_CM(double Tlab, double theta_CM) const;
        double Totalxs(double Tlab) const;
        double SampleCosTheta_CM(double Tlab, CLHEP::HepRandomEngine* engine) const;
        static double MinEnergy();
        static double MaxEnergy();

    private:
        std::vector<double> Cumulative(double Tlab) const;
        std::vector<double> fTabE;
        std::vector<std::vector<double>> fTabG;
        double fWmin;
        double fDW;
};

#endif