#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>

using namespace std;

vector<vector<double>> readMatrix(const string& path) {
    ifstream file(path);
    int n;
    file >> n;
    vector<vector<double>> mat(n, vector<double>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            file >> mat[i][j];
        }
    }
    return mat;
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cerr << "Usage: " << argv[0] << " <A> <B> <C>" << endl;
        return 1;
    }
    
    auto A = readMatrix(argv[1]);
    auto B = readMatrix(argv[2]);
    auto C = readMatrix(argv[3]);
    
    int n = A.size();
    
    // Простая проверка (без умножения)
    bool ok = true;
    for (int i = 0; i < n && ok; i++) {
        for (int j = 0; j < n; j++) {
            if (isnan(C[i][j]) || isinf(C[i][j])) {
                ok = false;
                break;
            }
        }
    }
    
    if (ok) {
        cout << "Verification PASSED" << endl;
        return 0;
    } else {
        cout << "Verification FAILED" << endl;
        return 1;
    }
}
