#include <iostream>
#include <fstream>
#include <vector>
#include <chrono>
#include <iomanip>
#include <omp.h>
#include <string>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;
using namespace chrono;

void setThreadCount(int threads) {
    omp_set_num_threads(threads);
}

#ifdef _WIN32
void setCoreAffinity(int cores) {
    HANDLE process = GetCurrentProcess();
    DWORD_PTR mask = 0;
    for (int i = 0; i < cores; i++) {
        mask |= (1ULL << i);
    }
    SetProcessAffinityMask(process, mask);
}
#endif

vector<vector<double>> loadMatrix(const string& path, int& n) {
    ifstream file(path);
    if (!file) {
        cerr << "Ошибка: не удалось открыть " << path << endl;
        exit(1);
    }
    file >> n;
    vector<vector<double>> mat(n, vector<double>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            file >> mat[i][j];
        }
    }
    return mat;
}

vector<vector<double>> multiplyMatrices(const vector<vector<double>>& A,
                                         const vector<vector<double>>& B) {
    int n = A.size();
    vector<vector<double>> C(n, vector<double>(n, 0.0));
    
    #pragma omp parallel for schedule(static)
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            double aik = A[i][k];
            for (int j = 0; j < n; j++) {
                C[i][j] += aik * B[k][j];
            }
        }
    }
    
    return C;
}

int main(int argc, char* argv[]) {
    if (argc < 6) {
        cout << "Использование: " << argv[0] << " <A> <B> <result> <threads> <cores>" << endl;
        return 1;
    }
    
    string fileA = argv[1];
    string fileB = argv[2];
    string fileRes = argv[3];
    int threads = atoi(argv[4]);
    int cores = atoi(argv[5]);
    
    setThreadCount(threads);
    #ifdef _WIN32
    setCoreAffinity(cores);
    #endif
    
    cout << "=== MATRIX MULTIPLICATION (OpenMP) ===" << endl;
    cout << "Threads: " << threads << " | Cores: " << cores << endl;
    
    int n;
    auto A = loadMatrix(fileA, n);
    auto B = loadMatrix(fileB, n);
    
    cout << "Matrix size: " << n << "x" << n << endl;
    
    auto start = high_resolution_clock::now();
    auto C = multiplyMatrices(A, B);
    auto end = high_resolution_clock::now();
    
    double elapsed = duration<double>(end - start).count();
    
    cout << "Time: " << elapsed << " seconds" << endl;
    
    ofstream out(fileRes);
    out << n << "\n";
    out << fixed << setprecision(6);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            out << C[i][j] << " ";
        }
        out << "\n";
    }
    out.close();
    
    return 0;
}
