#include <iostream>
using namespace std;

int main() {
    int n; cin>>n;
    int a[n];
    for (int i=0;i<n;i++){
        cin>>a[i];
    }
    int start=0,len=0;
    for (int i=0;i<n;i++){
        if (a[i]>0){
            len=1;
            break;
        }
    }
    if (len!=1){
        cout<<"0 -1";
        return 0;
    }
    for (int i=0;i<n-1;i++){
        int c=0;
        if (a[i]>0){
            c++;
            for (int j=i+1;j<n;j++){
                if (a[j]>0){
                    c++;
                } else break;
            }
        }
        if (len<c){
            start =i;
            len = c;
        }
    }
    cout<<len<<" "<<start;
    return 0;
}
