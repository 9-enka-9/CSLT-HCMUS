#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <string>
#include <climits>
#include "lab_07.h"
using namespace std;

int main(){
    
    // int na, nb;
    // cin>>na;
    // int arr[na];
    // for (int i=0;i<na;i++){
    //     cin>>arr[i];
    // }
    
    // cin>>nb;
    // int b[nb];
    // for (int i=0;i<nb;i++){
    //     cin>>b[i];
    // }
    
    // int **arr = calculate_product_matrix(a, b, na, nb);
    
    // for (int i = 0; i<na; i++){
    //     for (int j=0;j<nb;j++){
    //         cout<<arr[i][j]<<" ";
    //     }
    //     cout<<endl;
    // }
    
    int na,ma,nb,mb;
    cin>>ma>>na;
    int **arr1 = new int*[ma];

    for (int i=0;i<ma;i++){
        arr1[i]= new int[na];
        for (int j=0;j<na;j++){
            cin>>arr1[i][j];
        }
    }
    cout<<endl;
    cin>>mb>>nb;
    int **arr2 = new int*[mb];
    for (int i=0;i<mb;i++){
        arr2[i]= new int[nb];
        for (int j=0;j<nb;j++){
            cin>>arr2[i][j];
        }
    }
    
    int **b = multiply_matrices(arr1,arr2,ma,na,mb,nb);
    for (int i=0;i<ma;i++){
        for (int j=0;j<nb;j++){
            cout<<b[i][j]<<" ";
        }
        cout<<endl;
    }
    
    for (int i=0;i<ma;i++){
        delete[] b[i];
        b[i] = nullptr;
    }
    delete[] b;
    b=nullptr;
    
    for (int i=0;i<ma;i++){
        delete []arr1[i];
        arr1[i] = nullptr;
    }
    delete []arr1;
    arr1 = nullptr;
    
    for (int i=0;i<mb;i++){
        delete []arr2[i];
        arr2[i] = nullptr;
    }
    delete []arr2;
    arr2 = nullptr;
    
    // int arr1[100];
    // int arr2[100];
    // int n1, n2;
    // cin>>n1;
    // for (int i=0; i<n1; i++){
    //     cin>>arr1[i];
    // }
    // cin>>n2;
    // for (int i=0;i<n2;i++){
    //     cin>>arr2[i];
    // }
    // // int largestsum, largestlen;
    // // cout<<*find_largest_sum_subarray(arr,n,largestsum, largestlen)<< " "<<largestsum<<" "<<largestlen<<endl;
    
    // int nc;
    // int *a12 = merge_two_arrays(arr1, arr2, n1,n2, nc);
    // for (int i=0;i<nc;i++){
    //     cout<<a12[i]<<" ";
    // }
    // delete[] a12;
    // a12=nullptr;
    
    // // int sum, len;
    // // cout<<*find_longest_ascending_subarray(arr1, n1,len)<<" "<<len;
    return 0;
}