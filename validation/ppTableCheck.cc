//./ppTableCheck ../validation/ref/pp_pwa93_check.dat
#include "ppxsection.hh"
#include <cstdio>

int main(int, char** argv)
{
    PPxsection pp(std::string(PROJECT_DATA_DIR) + "/ppPWA93_dsg.dat", 5. * CLHEP::deg);
    std::ifstream in(argv[1]);
    double E, theta, sigma;
    double maxOnGrid = 0, maxBetween = 0;

    while (in >> E >> theta >> sigma)
    {
        double deviation = std::abs(pp.Diffxs_CM(E * CLHEP::MeV, theta * CLHEP::deg) / (sigma * CLHEP::millibarn) - 1);
        bool onGrid = std::abs(E * 10 - std::round(E * 10)) < 1e-6 && std::abs(theta * 10 - std::round(theta * 10)) < 1e-6;
        if (onGrid) maxOnGrid = std::max(maxOnGrid, deviation);
        else maxBetween = std::max(maxBetween, deviation);
    }

    std::printf("on grid points:      max |simulation / PWA93 - 1| = %.1e  (expected 0)\n", maxOnGrid);
    std::printf("between grid points: max |simulation / PWA93 - 1| = %.1e  (expected < 1e-3)\n", maxBetween);
}
