#include <bits/stdc++.h>
using namespace std;

struct FuzzySet {
    string name;
    double lowval, midval, highval;
    FuzzySet() {}
    FuzzySet(const string &n, double l, double m, double h)
        : name(n), lowval(l), midval(m), highval(h) {}

    double mu(double x) const {
        if (x <= lowval || x >= highval) return 0.0;
        if (fabs(x - midval) < 1e-9) return 1.0;
        if (x < midval) return (x - lowval) / (midval - lowval);   
        return (highval - x) / (highval - midval);                 
    }
};


struct ClippedSet {
    const FuzzySet *fs;
    double clip;
    ClippedSet(const FuzzySet *f = nullptr, double c = 0.0) : fs(f), clip(c) {}

    double area() const {
        if (!fs || clip <= 0.0) return 0.0;
        double a = (fs->highval - fs->lowval) / 2.0;
        double mu = clip;
        return a * ((2 * mu) - (mu * mu));
    }
};

int main(int argc, char **argv) {
    ios::sync_with_stdio(false);

    double maskedRegion, variance;
    if (argc >= 3) {
        maskedRegion = stod(argv[1]);
        variance = stod(argv[2]);
    } else {
        cout << "Enter MaskedRegion (0-100): ";
        cin >> maskedRegion;
        cout << "Enter Variance (0-300): ";
        cin >> variance;
    }

    vector<FuzzySet> maskedSets = {
        {"Very Low", 0.0, 5.0, 15.0},
        {"Low", 10.0, 17.5, 25.0},
        {"Moderate", 20.0, 30.0, 40.0},
        {"High", 35.0, 47.5, 60.0},
        {"Very High", 55.0, 77.5, 100.0}
    };

    vector<FuzzySet> varianceSets = {
        {"Very Low", 0.0, 40.0, 65.0},
        {"Low", 50.0, 75.0, 100.0},
        {"Moderate", 85.0, 110.0, 135.0},
        {"High", 120.0, 145.0, 170.0},
        {"Very High", 155.0, 180.0, 300.0}
    };

    vector<FuzzySet> classSets = {
        {"Not Infected", 0.0, 17.5, 35.0},
        {"Moderately Infected", 30.0, 47.5, 65.0},
        {"Highly Infected", 60.0, 75.0, 100.0}
    };

    cout << fixed << setprecision(10);
    cout << "Input: MaskedRegion = " << maskedRegion << ", Variance = " << variance << "\n\n";

    cout << "=== Degree of Membership (DOM) ===\n";
    vector<double> muMasked, muVariance;

    for (auto &fs : maskedSets) {
        double mu = fs.mu(maskedRegion);
        muMasked.push_back(mu);
        if (mu > 0.0)
            cout << "DOM(" << fs.name << ") = " << mu << "\n";
    }
    for (auto &fs : varianceSets) {
        double mu = fs.mu(variance);
        muVariance.push_back(mu);
        if (mu > 0.0)
            cout << "DOM(" << fs.name << ") = " << mu << "\n";
    }
    cout << "\n";

    vector<vector<int>> ruleOutput(5, vector<int>(5, 1));
    ruleOutput[0] = {1,1,0,0,0};
    ruleOutput[1] = {2,1,1,1,1};
    ruleOutput[2] = {2,2,1,1,1};
    ruleOutput[3] = {2,2,2,1,1};
    ruleOutput[4] = {2,2,2,2,1};

    cout << "=== Rule Evaluation ===\n";
    vector<ClippedSet> fired;

    for (size_t i = 0; i < maskedSets.size(); ++i) {
        for (size_t j = 0; j < varianceSets.size(); ++j) {
            double firing = min(muMasked[i], muVariance[j]);
            int outIdx = ruleOutput[i][j];
            if (firing > 0.0) {
                ClippedSet cs(&classSets[outIdx], firing);
                fired.push_back(cs);
                cout << "If MaskedRegion is " << maskedSets[i].name << " (" << muMasked[i] << ") and Variance is " << varianceSets[j].name << " (" << muVariance[j] << ") " << "Then " << classSets[outIdx].name << " (" << firing << ")\n";
            }
        }
    }
    cout << "\n";

    if (fired.empty()) {
        cout << "No rule fired.\n";
        return 0;
    }

    cout << "=== Defuzzification ===\n";
    double num = 0, den = 0;
    for (const auto &cs : fired) {
        double centroid = cs.fs->midval; 
        double A = cs.area();           
        num += centroid * A;
        den += A;
        cout << "Area(" << cs.fs->name << ") = " << A << " | Centroid = " << centroid << "\n";
    }
    double crisp = (den > 0) ? num / den : 0.0;
    cout << "Final centroid = " << crisp << "\n";

    cout << "\n=== Final Classification ===\n";
    vector<double> outMu;
    for (auto &fs : classSets) {
        double mu = fs.mu(crisp);
        outMu.push_back(mu);
        cout << "DOM(" << fs.name << ") = " << mu << "\n";
    }
    int bestIdx = max_element(outMu.begin(), outMu.end()) - outMu.begin();
    cout << "Classification: " << classSets[bestIdx].name << "\n";

    return 0;
}
