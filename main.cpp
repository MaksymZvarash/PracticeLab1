#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include <stdexcept>

using namespace std;

struct Node {
    double x, t, u;
};

vector<Node> readTable(const string& name) {
    ifstream f(name);
    if (!f.is_open())
        throw runtime_error("Файл не відкрито: " + name);

    vector<Node> v;
    Node n;
    while (f >> n.x >> n.t >> n.u)
        v.push_back(n);

    return v;
}

double interpolate(double x, const vector<Node>& v, bool isT) {
    for (size_t i = 0; i + 1 < v.size(); ++i) {
        if (v[i].x <= x && x <= v[i + 1].x) {
            double y1 = isT ? v[i].t : v[i].u;
            double y2 = isT ? v[i + 1].t : v[i + 1].u;
            return y1 + (y2 - y1) * (x - v[i].x) / (v[i + 1].x - v[i].x);
        }
    }
    throw runtime_error("x поза діапазоном таблиці");
}

double T(double x);
double U(double x);

double T(double x) {
    vector<Node> table;
    if (fabs(x) <= 1)
        table = readTable("dat_X_1_1.dat");
    else if (x < -1) {
        x = 1 / x;
        table = readTable("dat_X00_1.dat");
    } else {
        x = 1 / x;
        table = readTable("dat_X1_00.dat");
    }
    return interpolate(x, table, true);
}

double U(double x) {
    vector<Node> table;
    if (fabs(x) <= 1)
        table = readTable("dat_X_1_1.dat");
    else if (x < -1) {
        x = 1 / x;
        table = readTable("dat_X00_1.dat");
    } else {
        x = 1 / x;
        table = readTable("dat_X1_00.dat");
    }
    return interpolate(x, table, false);
}

double Gold(double x, double y) {
    if (x > y && y != 0) return x / y;
    if (x < y && x != 0) return y / x;
    throw runtime_error("Неможливе ділення (Gold)");
}

double Glr(double x, double y) {
    if (fabs(x) < 1)
        return x;
    if (fabs(x) >= 1 && fabs(y) < 1)
        return y;

    double d = x * x + y * y - 4;
    if (d > 0.1)
        return y / sqrt(d);

    throw runtime_error("Glr: умова переходу на Алгоритм 2");
}

double Srz(double x, double y, double z) {
    if (x > y)
        return T(x) + U(z) - T(y);
    else
        return T(y) + U(y) - U(z);
}

double Grs(double x, double y) {
    return
        0.1389 * Srz(x + y, Gold(x, y), Glr(x, x * y)) +
        1.8389 * Srz(x - y, Gold(y, x / 5), Glr(5 * x, x * y)) +
        0.83   * Srz(x - 0.9, Glr(y, x / 5), Gold(5 * y, y));
}

double fun1(double x, double y, double z) {
    return x * x * Grs(y, z)
         + y * y * Grs(x, z)
         + 0.33 * x * y * Grs(x, z);
}

double Gold1(double x, double y) {
    if (x > y && fabs(y) > 0.1) return y / x;
    if (x <= y && fabs(x) > 0.1) return 0.15;
    if (y == 0) return 0.1;
    throw runtime_error("Gold1");
}

double Glr1(double x, double y) {
    if (fabs(x) < 1) return x;
    return y;
}

double Grs1(double x, double y) {
    return
        0.14 * Srz(x + y, Gold1(x, y), Glr1(x, y)) +
        1.83 * Srz(x - y, Gold1(y, x / 5), Glr1(4 * x, x * y)) +
        0.83 * Srz(x, Glr1(y, x / 4), Gold1(4 * y, y));
}

double fun2(double x, double y, double z) {
    return x * Grs1(x, y) + y * Grs1(y, z) + z * Grs1(z, x);
}

double fun3(double x, double y, double z) {
    return 1.3498 * z + 2.2362 * y - 2.348 * x * y;
}

int main() {
    cout << "Введіть x, y, z:" << endl;
    double x, y, z;
    cin >> x >> y >> z;

    try {
        cout << "fun(x,y,z) = " << fun1(x, y, z) << endl;
    }
    catch (...) {
        try {
            cout << "fun(x,y,z) = " << fun2(x, y, z) << endl;
        }
        catch (...) {
            cout << "fun(x,y,z) = " << fun3(x, y, z) << endl;
        }
    }
    return 0;
}
