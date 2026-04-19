#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>

using namespace std;

// 計算 n x n 矩陣的行列式值
double calculateDeterminant(vector<vector<double>> matrix) {
    int n = matrix.size();
    double det = 1.0;

    for (int i = 0; i < n; i++) {
        // 1. 尋找主元素 (Pivot)：使用部分樞紐選擇法來提高數值穩定性
        int pivotRow = i;
        for (int j = i + 1; j < n; j++) {
            if (abs(matrix[j][i]) > abs(matrix[pivotRow][i])) {
                pivotRow = j;
            }
        }

        // 如果該行最大的元素趨近於 0，代表矩陣不可逆（線性相依），行列式為 0
        if (abs(matrix[pivotRow][i]) < 1e-9) {
            return 0.0;
        }

        // 2. 進行列交換
        if (pivotRow != i) {
            swap(matrix[i], matrix[pivotRow]);
            det *= -1.0; // 列交換會使行列式值變號
        }

        // 3. 利用列運算將主對角線下方的元素消去為 0
        for (int j = i + 1; j < n; j++) {
            double factor = matrix[j][i] / matrix[i][i];
            for (int k = i; k < n; k++) {
                matrix[j][k] -= factor * matrix[i][k];
            }
        }

        // 4. 累乘主對角線元素
        det *= matrix[i][i];
    }

    return det;
}

int main() {
    int n;
    cout << "請輸入方矩陣的大小 n: ";
    cin >> n;

    vector<vector<double>> matrix(n, vector<double>(n));
    cout << "請依序輸入 " << n << " x " << n << " 矩陣的元素:" << endl;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> matrix[i][j];
        }
    }

    double result = calculateDeterminant(matrix);

    // 輸出結果，避免出現 -0 的情況
    if (abs(result) < 1e-9) result = 0.0;

    cout << "該矩陣的行列式值為: " << result << endl;

    return 0;
}