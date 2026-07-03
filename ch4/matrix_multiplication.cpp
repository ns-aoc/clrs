#include <array>
#include <cassert>
#include <chrono>
#include <iostream>
#include <string>
#include <vector>

struct Matrix {
    const int start_i; // starts at 1
    const int start_j;
    const int size_i; // inclusive of endpoint
    const int size_j;

    int& operator()(const int i, const int j) const {
        return data[start_i + i - 2][start_j + j - 2];
    }

    bool operator==(const Matrix& other) const {
        if (size_i != other.size_i || size_j != other.size_j) {
            return false;
        }

        for (int i = 1; i <= size_i; ++i) {
            for (int j = 1; j < size_j; ++j) {
                if ((*this)(i, j) != other(i, j)) {
                    return false;
                }
            }
        }

        return true;
    }

    void printDimensions() const {
        std::cout << "start_i=" << start_i
                  << ", start_j=" << start_j
                  << ", size_i=" << size_i
                  << ", size_j=" << size_j << '\n';
    }

    void print() const {
        for (int i = start_i; i <= size_i; ++i) {
            for (int j = start_j; j <= size_j; ++j) {
                std::cout << (*this)(i, j) << ' ';
            }
            std::cout << '\n';
        }
        std::cout << '\n';
    }

    std::array<Matrix, 4> splitMatrix() const {
        const int half_size_i = size_i / 2;
        const int half_size_j = size_j / 2;

        const Matrix a11(data, start_i, start_j, half_size_i, half_size_j);
        const Matrix a12(data, start_i, start_j + half_size_j, half_size_i, size_j - half_size_j);
        const Matrix a21(data, start_i + half_size_i, start_j, size_i - half_size_i, half_size_j);
        const Matrix a22(data, start_i + half_size_i, start_j + half_size_j, size_i - half_size_i, size_j - half_size_j);

        // Check sizes
        assert(a11.size_i == a12.size_i);
        assert(a11.size_j + a12.size_j == size_j);
        assert(a12.size_j == a22.size_j);
        assert(a12.size_i + a22.size_i == size_i);
        assert(a11.size_j == a21.size_j);
        assert(a11.size_i + a21.size_i == size_i);
        assert(a21.size_i == a22.size_i);
        assert(a21.size_j + a22.size_j == size_j);

        // Check start points
        assert(a11.start_i == start_i);
        assert(a11.start_j == start_j);
        assert(a12.start_i == start_i);
        assert(a12.start_j == a11.start_j + a11.size_j);
        assert(a21.start_i == start_i + a11.size_i);
        assert(a21.start_j == start_j);
        assert(a22.start_i == a21.start_i);
        assert(a22.start_j == a12.start_j);

        return {a11, a12, a21, a22};
    };

protected:
    Matrix(std::vector<std::vector<int>>& data_,
           const int start_i_,
           const int start_j_,
           const int size_i_,
           const int size_j_)
        : data{data_}
        , start_i{start_i_}
        , start_j{start_j_}
        , size_i{size_i_}
        , size_j{size_j_} {
    }

private:
    std::vector<std::vector<int>>& data;
};

struct OwningMatrix : public Matrix {
    OwningMatrix(const int size_i, const int size_j)
        : Matrix(data, 1, 1, size_i, size_j)
        , data(size_i, std::vector<int>(size_j, 0)) {
    }

    // Randomly fills matrix with values in range [-5000, 5000)
    void randomFill() {
        srand(time(0));
        for (int i = 0; i < data.size(); ++i) {
            for (int j = 0; j < data[i].size(); ++j) {
                data[i][j] = (rand() % 10000) - 5000;
            }
        }
    }

    std::vector<std::vector<int>> data;
};

struct BadDimensionsError : public std::runtime_error {
    BadDimensionsError(const Matrix& a, const Matrix& b, const Matrix& c)
        : std::runtime_error(message(a, b, c)) {
    }

    static std::string message(const Matrix& a, const Matrix& b, const Matrix& c) {
        char msg[64] = { 0 };
        snprintf(msg,
                 64,
                 "Bad dimensions: A is %dx%d, B is %dx%d, C is %dx%d",
                 a.size_i,
                 a.size_j,
                 b.size_i,
                 b.size_j,
                 c.size_i,
                 c.size_j);
        return msg;
    }
};



void bruteForceMultiply(const Matrix& a, const Matrix& b, Matrix& c /* output */) {
    if (a.size_j != b.size_i || a.size_i != c.size_i || b.size_j != c.size_j) {
        throw BadDimensionsError(a, b, c);
    }

    // std::cout << "multiply: A is " << a.size_i << 'x' << a.size_j
    //           << ", B is " << b.size_i << 'x' << b.size_j
    //           << ", C is " << c.size_i << 'x' << c.size_j << '\n';

    for (int i = 1; i <= c.size_i; ++i) {
        for (int j = 1; j <= c.size_j; ++j) {
            for (int k = 1; k <= a.size_j /* = b.size_i */; ++k) {
                // std::cout << "i=" << i << ", j=" << j << ", k=" << k << '\n';
                c(i, j) += a(i, k) * b(k, j);
            }
        }
    }
}

OwningMatrix bruteForceMultiply(const Matrix& a, const Matrix& b) {
    OwningMatrix c(a.size_i, b.size_j);
    bruteForceMultiply(a, b, c);
    return c;
}


// n = max{a.size_i, (a.size_j == b.size_i), b.size_j}
// Base case = O(n^2)
// Recursive relation: T(n) <= 8T(ceil(n/2)) + O(1)
void multiply(const Matrix& a, const Matrix& b, Matrix& c /* output */) {
    if (a.size_j != b.size_i || a.size_i != c.size_i || b.size_j != c.size_j) {
        throw BadDimensionsError(a, b, c);
    }

    // std::cout << "multiply: A is " << a.size_i << 'x' << a.size_j
    //           << ", B is " << b.size_i << 'x' << b.size_j
    //           << ", C is " << c.size_i << 'x' << c.size_j << '\n';

    // Base case - brute force algorithm
    if (a.size_i == 1 || a.size_j == 1 || b.size_i == 1 || b.size_j == 1) {
        bruteForceMultiply(a, b, c);
        return;
    }

    // Divide
    const auto [a11, a12, a21, a22] = a.splitMatrix();
    const auto [b11, b12, b21, b22] = b.splitMatrix();
    auto [c11, c12, c21, c22] = c.splitMatrix();

    // Conquer
    multiply(a11, b11, c11);
    multiply(a11, b12, c12);
    multiply(a21, b11, c21);
    multiply(a21, b12, c22);
    multiply(a12, b21, c11);
    multiply(a12, b22, c12);
    multiply(a22, b21, c21);
    multiply(a22, b22, c22);
}

OwningMatrix multiply(const Matrix& a, const Matrix& b) {
    OwningMatrix c(a.size_i, b.size_j);
    multiply(a, b, c);
    return c;
}

int main() {
    srand(time(0));

    for (int testNum = 0; testNum < 5; ++testNum) {
        // Randomly generate the dimensions of the matrices in the range [1, 1000]
        const int dim1 = 1 + (rand() % 999);
        const int dim2 = 1 + (rand() % 999);
        const int dim3 = 1 + (rand() % 999);

        OwningMatrix a(dim1, dim2);
        a.randomFill();

        OwningMatrix b(dim2, dim3);
        b.randomFill();

        const auto bruteForceStart = std::chrono::steady_clock::now();
        const OwningMatrix bruteForceResult = bruteForceMultiply(a, b);
        const auto bruteForceEnd = std::chrono::steady_clock::now();
        const std::chrono::duration<double> bruteForceDiff = bruteForceEnd - bruteForceStart;

        const auto recursiveStart = std::chrono::steady_clock::now();
        const OwningMatrix recursiveResult = multiply(a, b);
        const auto recursiveEnd = std::chrono::steady_clock::now();
        const std::chrono::duration<double> recursiveDiff = recursiveEnd - recursiveStart;

        assert(recursiveResult == bruteForceResult);
        assert(recursiveResult.size_i == dim1);
        assert(recursiveResult.size_j == dim3);

        std::cout << "Brute force: " << bruteForceDiff << "\tRecursive: " << recursiveDiff << '\n';
    }

    return 0;
}