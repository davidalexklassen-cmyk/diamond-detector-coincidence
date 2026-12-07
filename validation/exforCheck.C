// root -l -b -q exforCheck.C

vector<vector<double>> table;

double PWA93(double E, double thetaDeg)
{
    if (thetaDeg > 90) thetaDeg = 180 - thetaDeg;
    int i = 0;
    while (table[i + 1][0] < E) i++;
    double fe = (E - table[i][0]) / (table[i + 1][0] - table[i][0]);
    int j = int(thetaDeg * 10);
    double fa = thetaDeg * 10 - j;
    double low  = (1 - fa) * table[i][j] + fa * table[i][j + 1];
    double high = (1 - fa) * table[i + 1][j] + fa * table[i + 1][j + 1];
    return (1 - fe) * low + fe * high;
}

void exforCheck()
{
    ifstream tab("../data/ppPWA93_dsg.dat");
    string line;
    while (getline(tab, line))
    {
        if (line[0] == '#') continue;
        istringstream s(line);
        table.push_back(vector<double>(istream_iterator<double>(s), istream_iterator<double>()));
    }

    map<string, vector<double>> ratio;
    ifstream in("ref/pp_exfor.dat");
    while (getline(in, line))
    {
        if (line[0] == '#') continue;
        istringstream s(line);
        double E, theta, sigma, dsigma;
        string frameTheta, frameSigma, dataset;
        s >> E >> theta >> frameTheta >> sigma >> dsigma >> frameSigma >> dataset;

        double g = sqrt(1 + E / 1876.5);
        double th = theta * TMath::DegToRad();
        double thCM = (frameTheta == "L") ? 2 * atan(g * tan(th)) : th;
        if (frameSigma == "L")
        {
            double thLab = (frameTheta == "L") ? th : atan(tan(thCM / 2) / g);
            double c = cos(thLab), sn = sin(thLab);
            sigma /= 4 * g * g * c / pow(c * c + g * g * sn * sn, 2);
        }

        ratio[dataset].push_back(sigma / PWA93(E, thCM * TMath::RadToDeg()));
    }

    for (auto& [name, r] : ratio)
    {
        double sum = 0;
        for (double x : r) sum += x;
        printf("%-20s %3zu points: experiment / PWA93 = %.3f\n", name.c_str(), r.size(), sum / r.size());
    }
}