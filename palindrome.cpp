#include<iostream>
#include<limits.h>
using namespace std;
class Solution{
    public:
    bool isPalindrome(int x){
        if(x<0) return false;
        int s=0;
        int prev=x;
        while(x!=0){
            int res=x%10;
            if(s>(INT_MAX/10)|| s==(INT_MAX/10 )&& res>7) {return false;}
            s= s*10+res;
            x=x/10;
        }
        return s==prev;
    }
};
int main() {
    Solution solution;
    int num;

    cout << "Enter an integer: ";
    cin >> num;

    if (solution.isPalindrome(num)) {
        cout << num << " is a palindrome." << endl;
    } else {
        cout << num << " is not a palindrome." << endl;
    }

    return 0;
}