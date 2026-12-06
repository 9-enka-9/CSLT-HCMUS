#include<iostream>
using namespace std;


void input(int *&a, int &n, int &maxsize){
    cin>>n;
    if (n>=maxsize){
        maxsize=n*2;
        int *arr = new int[maxsize];
        delete [] a;
        a = arr;
    }
    for (int i=0;i<n;i++){
        cin>>a[i];
    }
}

void insert(int *&a, int &n, int &maxsize, int x, int k){
    if (n+1>=maxsize){
        maxsize*=2;
        int *newA = new int[maxsize];
        for (int i=0;i<k;i++){
            newA[i] = a[i]; 
        }
        newA[k] = x;
        for (int i=k+1;i<n+1;i++){
            newA[i] = a[i-1];
        }
        n++;
        a = newA;
        delete[] a;
        return;
    }
    n++;
    for (int i=n;i>k;i--){
        a[i] = a[i-1];
    }
    a[k] = x;
}

double average(const int *a, const int n){
    double s =0;
    int c=0;
    for (int i=0;i<n;i++){
        if (a[i]>0){
            s+=a[i];
            c++;
        }
    }
    if (c!=0){
        return s/c;
    } else return 0;
}

bool checkPrime(int n){
    if (n<2) return false;
    for (int i=2;i<n;i++){
        if (n%i==0) return false;
    }
    return true;
}

int *primes(const int *a, const int n, int &lenPrime){
    int *pr = new int [n];
    lenPrime=0;
    for (int i=0;i<n;i++){
        if (checkPrime(a[i])){
            pr[lenPrime++] = a[i];
        }
    }
    return pr;
}

void sortArr(int *a, int n){
    for (int i=0;i<n-1;i++){
        int minIndex = i;
        for (int j=i+1;j<n;j++){
            if (a[j]<a[minIndex]){
                minIndex = j;
            }
        }
        int tmp = a[minIndex];
        a[minIndex] = a[i];
        a[i]=tmp;
    }
    for (int i=0;i <n;i++){
        cout<<a[i]<<" ";
    }
}

void insertPr(int *&a, int &n,int &maxsize, int x){
    int k=n;
    for (int i=0;i<n;i++){
        if (a[i]>=x) {
            k=i;
            break;
        }
    }
    insert(a,n,maxsize,x,k);
}

int main(){
    int n, maxsize=100;
    int *a=new int[maxsize];
    input(a,n,maxsize);
    
    // int x, k;
    // cin>>x>>k;
    // insert(a,n,maxsize,x,k);
    // for (int i=0;i<n;i++){
    //     cout<<a[i]<<" ";
    // }
    
    // cout<<endl<<average(a,n);
    
    int lenPrime;
    int *prime = primes(a, n, lenPrime);
    for (int i=0;i<lenPrime;i++){
        cout<<prime[i]<<" ";
    }
    
    cout<<endl;
    sortArr(prime, lenPrime);
    
    cout<<endl;
    int x; cin>>x;
    insertPr(prime, lenPrime, n, x);
    for (int i=0;i<lenPrime;i++){
        cout<<prime[i]<<" ";    
    }
    cout<<endl;
    
    int maxsizeb=100, nb;
    int *b = new int[maxsizeb];
    input(b,nb,maxsizeb);
    sortArr(b, nb);
    
    int *merge = new int[nb+lenPrime];
    int i1=0, i2=0, i=0;
    while (i1<lenPrime and i2<nb){
        if (prime[i1]<b[i2]){
            merge[i++] = prime[i1++];
        } else merge[i++] = b[i2++];
    }
    while (i1<lenPrime){
        merge[i++] = prime[i1++];
    }
    while (i2<nb){
        merge[i++] = b[i2++];
    }
    for (int c=0;c<i;c++){
        cout<<merge[c]<<" ";
    }
}