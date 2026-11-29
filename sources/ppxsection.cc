#include "ppxsection.hh"
#include <algorithm>

namespace 
{
    constexpr double kMinE = 0.1 * CLHEP::MeV;
    constexpr double kMaxE = 50. * CLHEP::MeV;
    constexpr int kNW = 512;
}

double PPxsection::MinEnergy() {return kMinE;}
double PPxsection::MaxEnergy() {return kMaxE;}

PPxsection::PPxsection(const std::string& tableFile, double thetaMin_CM)
{
    std::ifstream file(tableFile);
    if (!file.is_open()) throw std::runtime_error("ppxsection.cc: failed to open" + tableFile);

    std::string line;
    while (std::getline(file, line))
    {
        if(line.empty() || line[0] == '#') continue;

        std::istringstream ss(line);
        double t,v;
        ss >> t;
        std::vector<double> g;

    for (int j = 1; ss >> v; ++j) g.push_back(v * CLHEP::millibarn * std::pow(std::sin(0.5 * j * 0.1 * CLHEP::deg), 4));

    if(g.size() != 900) throw std::runtime_error("ppxsection.cc problem in xs data " + tableFile);

    fTabE.push_back(t* CLHEP::MeV);
    fTabG.push_back(g);

    }

    fWmin = std::log(1. - std::cos(thetaMin_CM));
    fDW = -fWmin / (kNW - 1);
}


double PPxsection::Diffxs_CM(double Tlab, double theta) const
{
    double d = theta / CLHEP::deg;
    if (d > 90.) d = 180. - d;
    const double x = std::clamp(d / 0.1, 1., 900.) - 1.;
    const int j = std::min(int(x), 898);
    const double fa = x - j;

    const int i = std::clamp(int(std::upper_bound(fTabE.begin(), fTabE.end(), Tlab) - fTabE.begin()) - 1, 0, int(fTabE.size()) - 2);
    const double fe = std::clamp((Tlab - fTabE[i]) / (fTabE[i + 1] - fTabE[i]), 0., 1.);

    auto g = [&](int k) {return (1. - fa) * fTabG[k][j] + fa * fTabG[k][j+1];};
    return ((1. - fe) * g(i) + fe * g(i + 1)) / std::pow(std::sin(0.5 * d * CLHEP::deg), 4);
}   

std::vector<double> PPxsection::Cumulative(double Tlab) const
{
    std::vector<double> cdf(kNW, 0.);
    double prev = 0.;
    for (int j = 0; j < kNW; ++j)
    {
        const double omc = std::exp(fWmin + j * fDW);
        const double pdf = Diffxs_CM(Tlab, std::acos(1. - omc)) * CLHEP::twopi * omc;
        if (j > 0) cdf[j] = cdf[j - 1] + 0.5 * (pdf + prev) * fDW;
        prev = pdf;
    }
    return cdf;
}

double PPxsection::Totalxs(double Tlab) const
{
    if (Tlab < kMinE || Tlab > kMaxE) return 0.;
    return Cumulative(Tlab).back();
}

double PPxsection::SampleCosTheta_CM(double Tlab, CLHEP::HepRandomEngine* engine) const
{
    //const std::vector<double> cdf = Cumulative(Tlab); // this is the uncached version (12x slower)

    //caching with bins of 100 keV and linear interpolation in every thread
    // 
    thread_local std::map<int, std::vector<double>> cache;

    const double dE = 100. * CLHEP::keV;
    const int k0 = int(Tlab / dE);
    const double frac = Tlab / dE -k0;

    for (int k :{k0, k0 + 1})
        if (cache[k].empty())
        {
            cache[k] = Cumulative(std::max(k*dE, kMinE));
            for (double& v : cache[k]) v/= cache[k].back();
        }

    const auto &lo = cache[k0];
    const auto &hi = cache[k0 + 1];

    std::vector<double> cdf(kNW);
    
    for (int j = 0; j < kNW; ++j) 
        cdf[j] = (1. - frac) * lo[j] + frac * hi[j];

    //
    const double target = engine->flat() * cdf.back();
    const int j = std::clamp(int(std::upper_bound(cdf.begin(), cdf.end(), target) - cdf.begin()) - 1, 0, kNW - 2);
    const double g = (target - cdf[j]) / (cdf[j + 1] - cdf[j]);
    const double w = fWmin + (j + g) * fDW;
    return 1. - std::exp(w);
}