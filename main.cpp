#include <iostream>
#include <string>
using namespace std;

string digits[10] = {"零", "壹", "貳", "參", "肆", "伍", "陸", "柒", "捌", "玖"};
string units[4] = {"", "拾", "佰", "仟"};

string convertSection(int num, bool &hasZero) {
    string res = "";
    int d[4];
    for (int i = 0; i < 4; i++) {
        d[i] = num % 10;
        num /= 10;
    }
    
    for (int i = 3; i >= 0; i--) {
        if (d[i] == 0) {
            if (!res.empty() || hasZero) {
                hasZero = true;
            }
        } else {
            if (hasZero) {
                res += "零";
                hasZero = false;
            }
            res += digits[d[i]] + units[i];
        }
    }
    return res;
}

int main() {
    int n;
    
    while (cin >> n) {
        if (n == 0) {
            cout << "零\n";
            continue;
        }
        
        int yi = n / 100000000;
        int wan = (n / 10000) % 10000;
        int one = n % 10000;
        
        string ans = "";
        bool hasZero = false;
        
        if (yi > 0) {
            ans += convertSection(yi, hasZero) + "億";
            hasZero = false;
        }
        if (wan > 0) {
            if (yi > 0 && wan < 1000) hasZero = true;
            ans += convertSection(wan, hasZero) + "萬";
            hasZero = false;
        } else if (yi > 0) {
            hasZero = true;
        }
        if (one > 0) {
            if ((yi > 0 || wan > 0) && one < 1000) {
                if (one >= 100 && wan > 0 && wan % 10 == 0) {
                    hasZero = false;
                } else {
                    hasZero = true;
                }
            }
            ans += convertSection(one, hasZero);
        }
        
        cout << ans << "\n";
    }
    
    return 0;
}