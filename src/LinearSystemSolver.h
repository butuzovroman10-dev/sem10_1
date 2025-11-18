#ifndef LINEARSYSTEMSOLVER_H
#define LINEARSYSTEMSOLVER_H

#include <vector>
#include <string>

struct MethodResult {
    std::vector<double> solution;
    int iterations;
    double residual;
    double error;
    double computationTime;
};

class LinearSystemSolver {
private:
    std::vector<std::vector<double>> A;
    std::vector<double> b;
    int n;
    
    double calculateResidual(const std::vector<double>& x);
    bool isDiagonallyDominant();
    
public:
    LinearSystemSolver(const std::vector<std::vector<double>>& coeffs, 
                      const std::vector<double>& rhs);
    
    MethodResult gaussMethod(const std::vector<double>& exactSolution);
    MethodResult gaussSeidelMethod(const std::vector<double>& exactSolution, double tolerance = 1e-6);
    MethodResult jacobiMethod(const std::vector<double>& exactSolution, double tolerance = 1e-6);
    
    std::vector<std::vector<double>> getMatrix() const { return A; }
    std::vector<double> getVector() const { return b; }
    int getSize() const { return n; }
    
    double calculateError(const std::vector<double>& x, const std::vector<double>& exact);
    void printSystem();
};

#endif