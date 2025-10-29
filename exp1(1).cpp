#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <ctime>
#include <random>

using namespace std;

// 复数类定义
class Complex {
private:
    double real;   // 实部
    double imag;   // 虚部
public:
    Complex(double r = 0, double i = 0) : real(r), imag(i) {}

    // 获取实部、虚部
    double getReal() const { return real; }
    double getImag() const { return imag; }

    // 设置实部、虚部
    void setReal(double r) { real = r; }
    void setImag(double i) { imag = i; }

    // 计算复数的模
    double getMod() const {
        return sqrt(real * real + imag * imag);
    }

    // 重载 == 运算符，判断两个复数是否相等（实部和虚部均相同）
    bool operator==(const Complex& other) const {
        return real == other.real && imag == other.imag;
    }

    // 重载 << 运算符，用于输出复数
    friend ostream& operator<<(ostream& os, const Complex& c) {
        os << c.real << (c.imag >= 0 ? "+" : "") << c.imag << "i";
        return os;
    }
};

// 生成随机复数向量
vector<Complex> generateRandomComplexVector(int size) {
    vector<Complex> vec;
    default_random_engine e(time(0));
    uniform_real_distribution<double> u(-100, 100);
    for (int i = 0; i < size; ++i) {
        vec.push_back(Complex(u(e), u(e)));
    }
    return vec;
}

// 置乱向量
void shuffleVector(vector<Complex>& vec) {
    random_shuffle(vec.begin(), vec.end());
}

// 查找复数（实部和虚部均相同）
int findComplex(const vector<Complex>& vec, const Complex& target) {
    for (int i = 0; i < vec.size(); ++i) {
        if (vec[i] == target) {
            return i;
        }
    }
    return -1; // 未找到
}

// 插入复数到指定位置
void insertComplex(vector<Complex>& vec, int pos, const Complex& c) {
    vec.insert(vec.begin() + pos, c);
}

// 删除指定位置的复数
void deleteComplex(vector<Complex>& vec, int pos) {
    vec.erase(vec.begin() + pos);
}

// 向量唯一化（去除重复元素）
void uniqueVector(vector<Complex>& vec) {
    vector<Complex> uniqueVec;
    for (const auto& c : vec) {
        bool isUnique = true;
        for (const auto& u : uniqueVec) {
            if (c == u) {
                isUnique = false;
                break;
            }
        }
        if (isUnique) {
            uniqueVec.push_back(c);
        }
    }
    vec = uniqueVec;
}

// 冒泡排序（按模排序，模相同按实部排序）
void bubbleSort(vector<Complex>& vec) {
    int n = vec.size();
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < n - i - 1; ++j) {
            double mod1 = vec[j].getMod();
            double mod2 = vec[j + 1].getMod();
            if (mod1 > mod2 || (mod1 == mod2 && vec[j].getReal() > vec[j + 1].getReal())) {
                swap(vec[j], vec[j + 1]);
            }
        }
    }
}

// 归并排序（按模排序，模相同按实部排序）
void merge(vector<Complex>& vec, int left, int mid, int right) {
    vector<Complex> temp;
    int i = left, j = mid + 1;
    while (i <= mid && j <= right) {
        double mod1 = vec[i].getMod();
        double mod2 = vec[j].getMod();
        if (mod1 < mod2 || (mod1 == mod2 && vec[i].getReal() < vec[j].getReal())) {
            temp.push_back(vec[i++]);
        } else {
            temp.push_back(vec[j++]);
        }
    }
    while (i <= mid) temp.push_back(vec[i++]);
    while (j <= right) temp.push_back(vec[j++]);
    for (int k = 0; k < temp.size(); ++k) {
        vec[left + k] = temp[k];
    }
}

void mergeSort(vector<Complex>& vec, int left, int right) {
    if (left >= right) return;
    int mid = (left + right) / 2;
    mergeSort(vec, left, mid);
    mergeSort(vec, mid + 1, right);
    merge(vec, left, mid, right);
}

// 区间查找（找模介于m1和m2之间的元素）
vector<Complex> rangeSearch(const vector<Complex>& vec, double m1, double m2) {
    vector<Complex> res;
    for (const auto& c : vec) {
        double mod = c.getMod();
        if (mod >= m1 && mod <= m2) {
            res.push_back(c);
        }
    }
    return res;
}

int main() {
    // 测试复数向量操作
    vector<Complex> compVec = generateRandomComplexVector(10);
    cout << "随机生成的复数向量：" << endl;
    for (const auto& c : compVec) {
        cout << c << " 模：" << c.getMod() << endl;
    }

    shuffleVector(compVec);
    cout << "\n置乱后的复数向量：" << endl;
    for (const auto& c : compVec) {
        cout << c << endl;
    }

    Complex target = compVec[0];
    int pos = findComplex(compVec, target);
    cout << "\n查找 " << target << " 的位置：" << pos << endl;

    insertComplex(compVec, 2, Complex(10, 20));
    cout << "\n插入复数 (10+20i) 到位置2后：" << endl;
    for (const auto& c : compVec) {
        cout << c << endl;
    }

    deleteComplex(compVec, 2);
    cout << "\n删除位置2的复数后：" << endl;
    for (const auto& c : compVec) {
        cout << c << endl;
    }

    uniqueVector(compVec);
    cout << "\n唯一化后的复数向量：" << endl;
    for (const auto& c : compVec) {
        cout << c << endl;
    }

    // 测试排序
    vector<Complex> sortVec = generateRandomComplexVector(10);
    cout << "\n排序前的复数向量（按模和实部）：" << endl;
    for (const auto& c : sortVec) {
        cout << c << " 模：" << c.getMod() << endl;
    }

    // 冒泡排序计时
    clock_t start = clock();
    bubbleSort(sortVec);
    clock_t end = clock();
    cout << "\n冒泡排序后：" << endl;
    for (const auto& c : sortVec) {
        cout << c << " 模：" << c.getMod() << endl;
    }
    cout << "冒泡排序耗时：" << (end - start) / (double)CLOCKS_PER_SEC << " 秒" << endl;

    // 归并排序计时
    vector<Complex> mergeVec = generateRandomComplexVector(10);
    start = clock();
    mergeSort(mergeVec, 0, mergeVec.size() - 1);
    end = clock();
    cout << "\n归并排序后：" << endl;
    for (const auto& c : mergeVec) {
        cout << c << " 模：" << c.getMod() << endl;
    }
    cout << "归并排序耗时：" << (end - start) / (double)CLOCKS_PER_SEC << " 秒" << endl;

    // 测试区间查找
    vector<Complex> searchVec = generateRandomComplexVector(10);
    cout << "\n用于区间查找的复数向量：" << endl;
    for (const auto& c : searchVec) {
        cout << c << " 模：" << c.getMod() << endl;
    }
    vector<Complex> result = rangeSearch(searchVec, 50, 80);
    cout << "\n模介于50到80之间的复数：" << endl;
    for (const auto& c : result) {
        cout << c << " 模：" << c.getMod() << endl;
    }

    return 0;
}
