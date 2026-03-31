#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    // Read the compressed image
    vector<vector<int>> compressed(m, vector<int>(n));
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> compressed[i][j];
        }
    }

    // Create the expanded image (3m x 3n)
    vector<vector<int>> expanded(3 * m, vector<int>(3 * n));

    // Process each pixel in the expanded image
    for (int i = 0; i < 3 * m; i++) {
        for (int j = 0; j < 3 * n; j++) {
            // Check if this is a center pixel
            if (i % 3 == 1 && j % 3 == 1) {
                // Center pixel: use the compressed value
                expanded[i][j] = compressed[i / 3][j / 3];
            } else {
                // Non-center pixel: calculate based on nearby centers
                vector<int> classA;  // Manhattan distance 1
                vector<int> classB;  // Manhattan distance 2

                // Check all possible center positions
                for (int ci = 1; ci < 3 * m; ci += 3) {
                    for (int cj = 1; cj < 3 * n; cj += 3) {
                        int manhattanDist = abs(i - ci) + abs(j - cj);
                        if (manhattanDist == 1) {
                            classA.push_back(compressed[ci / 3][cj / 3]);
                        } else if (manhattanDist == 2) {
                            classB.push_back(compressed[ci / 3][cj / 3]);
                        }
                    }
                }

                // Calculate grayscale based on the rules
                double grayscale = 0.0;
                if (classA.empty() && !classB.empty()) {
                    // Rule 1: No A-class, use B-class average
                    double sum = 0;
                    for (int val : classB) sum += val;
                    grayscale = sum / classB.size();
                } else if (!classA.empty() && classB.empty()) {
                    // Rule 2: No B-class, use A-class average
                    double sum = 0;
                    for (int val : classA) sum += val;
                    grayscale = sum / classA.size();
                } else if (!classA.empty() && !classB.empty()) {
                    // Rule 3: Both exist
                    double sumA = 0, sumB = 0;
                    for (int val : classA) sumA += val;
                    for (int val : classB) sumB += val;
                    double avgA = sumA / classA.size();
                    double avgB = sumB / classB.size();
                    grayscale = avgA * 0.8 + avgB * 0.2;
                }

                // Floor the result
                expanded[i][j] = (int)floor(grayscale);
            }
        }
    }

    // Output the expanded image
    for (int i = 0; i < 3 * m; i++) {
        for (int j = 0; j < 3 * n; j++) {
            if (j > 0) cout << " ";
            cout << expanded[i][j];
        }
        cout << endl;
    }

    return 0;
}
