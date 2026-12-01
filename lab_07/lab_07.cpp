#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <sstream>
#include <string>
#include <climits>

using namespace std;

void generate_random_matrix(int **&A, int &m, int &n){
    A = new int* [m];
    for (int i=0;i<m;i++){
        A[i] = new int [n];
        for (int j=0;j<n;j++){
            A[i][j] = rand()%100;
        }
    }
}

int** calculate_product_matrix(int *a, int *b, int na, int nb){
    int **product = new int*[na];
    for (int i=0;i<na;i++){
        product[i] = new int[nb];
        for (int j=0;j<nb;j++){
            product[i][j] = a[i] * b[j];
        }
    }
    return product;
}

void swap_rows(int **a, int rows, int cols, int first_row, int second_row){
    if (first_row == second_row){
        return;
    }
    
    int *temp = *(a + first_row);
    *(a + first_row) = *(a + second_row);
    *(a + second_row) = temp;

}

void swap_columns(int **a, int rows, int cols, int first_col, int second_col){
    if (first_col == second_col){
        return;
    }
    for (int i=0;i<rows;i++){
        int temp = a[i][first_col];
        a[i][first_col] = a[i][second_col];
        a[i][second_col] = temp;
    }
}

int** transpose_matrix(int **a, int m, int n){
    int **b = new int*[n];
    
    for (int i=0;i<n;i++){
        b[i] = new int[m];
        for (int j=0;j<m;j++){
            b[i][j] = a[j][i];
        }
    }
    
    return b;
}

int** concatenate_matrices_by_row(int **a, int **b, int m, int n){
    int **con = new int*[2*m];
    for (int i =0;i<m;i++){
        con[i] = new int[n];
        for (int j=0;j<n;j++){
            con[i][j] = a[i][j];
        }
    }
    
    for (int i =m;i<2*m;i++){
        con[i] = new int[n];
        for (int j=0;j<n;j++){
            con[i][j] = b[i-m][j];
        }
    }
    return con;
    
}

int** concatenate_matrices_by_col(int **a, int **b, int m, int n){
    int **con = new int*[m];
    for (int i=0;i<m;i++){
        con[i] = new int[2*n];
        for (int j =0;j<n;j++){
            con[i][j] = a[i][j];
        }
        for (int j=n;j<2*n;j++){
            con[i][j] = b[i][j-n];
        }
    }
    
    return con;
}

int** multiply_matrices(int **a, int **b, int ma, int na, int mb, int nb){
    int **product = new int*[ma];
    // na == mb 
    for (int i=0;i<ma; i++){
        product[i] = new int[nb];
        for (int j=0;j<nb;j++){
            product[i][j]=0;
            for (int k=0;k<mb;k++){
                product[i][j]+= a[i][k] * b[k][j];             
            }
        }
    }
    return product;
}

int** find_largest_submatrix(int **a, int m, int n, int &m_sub, int &n_sub) {
    int **prefix_col = new int*[m + 1];
    for (int r = 0; r <= m; r++) {
        prefix_col[r] = new int[n];
        for (int c = 0; c < n; c++) {
            if (r == 0) {
                prefix_col[r][c] = 0;
            } else {
                prefix_col[r][c] = prefix_col[r - 1][c] + a[r - 1][c];
            }
        }
    }

    int best_sum = a[0][0];
    int best_top = 0, best_left = 0, best_bottom = 0, best_right = 0;

    for (int top = 0; top < m; top++) {
        for (int bottom = top; bottom < m; bottom++) {
            int cur_sum = 0;
            int cur_left = 0;

            for (int right = 0; right < n; right++) {
                int col_val = prefix_col[bottom + 1][right] - prefix_col[top][right];

                if (right == 0 || cur_sum + col_val < col_val) {
                    cur_sum = col_val;
                    cur_left = right;
                } else {
                    cur_sum += col_val;
                }

                if (cur_sum > best_sum) {
                    best_sum = cur_sum;
                    best_top = top;
                    best_left = cur_left;
                    best_bottom = bottom;
                    best_right = right;
                }
            }
        }
    }

    for (int r = 0; r <= m; r++) {
        delete[] prefix_col[r];
    }
    delete[] prefix_col;

    m_sub = best_bottom - best_top + 1;
    n_sub = best_right - best_left + 1;

    int **sub = new int*[m_sub];
    for (int i = 0; i < m_sub; i++) {
        sub[i] = new int[n_sub];
        for (int j = 0; j < n_sub; j++) {
            sub[i][j] = a[best_top + i][best_left + j];
        }
    }

    return sub;
}








// int* find_largest_sum_subarray(int *a, int n, int &largest_sum, int &subarray_length){
//     int maxsum=*a;
//     int *maxptr=a;
//     int maxlen=1;
//     for (int i=0;i<n;i++){
//         int sum=*(a+i);
//         if (sum>maxsum){
//             maxsum=sum;
//             maxlen = 1;
//             maxptr = a+i;
//         }
//         for (int j=i+1;j<n;j++){
//             sum+= *(a+j);
//             if (sum>maxsum){
//                 maxsum=sum;
//                 maxlen = j-i+1;
//                 maxptr = a+i;
//             }
//         }
//     }
//     largest_sum = maxsum;
//     subarray_length = maxlen;
//     return maxptr;
// }

// int* find_longest_ascending_subarray(int *a, int n, int &subarray_length){
//     int maxlen=1;
//     int *maxptr = a;
//     for (int i=1;i<n;i++){
//         int len=1;
//         for (int j=i;j<n;j++){
//             if (*(a+j)>*(a+j-1)){
//                 len++;
//             } else break;
//         }
//         if (len>maxlen){
//             maxlen=len;
//             maxptr = a+i-1;
//         }
//     }
//     subarray_length = maxlen;
//     return maxptr;
// }

// void swap_arrays(int *&a, int *&b, int &na, int &nb){
//     int *t = a;
//     a = b;
//     b = t;
    
//     int lent=na;
//     na = nb;
//     nb = lent;
// }

// int* concatenate_two_arrays(int *a, int *b, int na, int nb){
//     int *ray = new int[na+nb];
//     for (int i=0;i<na;i++){
//         ray[i]=a[i];
//     }
//     for (int i=0;i<nb;i++){
//         ray[i+na] = b[i];
//     }
//     return ray;
// }

// int* merge_two_arrays(int *a, int *b, int na, int nb, int &nc) {
//     int total = na + nb;
//     int *temp = concatenate_two_arrays(a, b, na, nb);
//     for (int i = 0; i < total - 1; i++) {
//         int min_index = i;
//         for (int j = i + 1; j < total; j++) {
//             if (temp[j] < temp[min_index]) {
//                 min_index = j;
//             }
//         }
//         int t = temp[min_index];
//         temp[min_index] = temp[i];
//         temp[i] = t;
//     }

//     nc = 1;
//     for (int i = 1; i < total; i++) {
//         if (temp[i] != temp[i - 1]) {
//             nc++;
//         }
//     }

//     int *res = new int[nc];
//     int idx = 0;
//     res[idx++] = temp[0];
//     for (int i = 1; i < total; i++) {
//         if (temp[i] != temp[i - 1]) {
//             res[idx++] = temp[i];
//         }
//     }
    
//     delete[] temp;

//     return res;
// }





// void swap(int *a, int *b){
//     int temp = *a;
//     *a = *b;
//     *b = temp;
// }

// int* sum(int *a, int *b){
//     int *p = new int((*a)+(*b));
//     return p;
// }

// void input_array(int *&a, int &n){
//     cin>>n;
//     a = new int[n];
//     for (int* p=a; p<a+n; p++){
//         cin>>*p;
//     } 
// }

// void print_array(int *a, int n){
//     for (int *p = a; p<a+n; p++){
//         cout<<*p;
//         if (p!=a+n-1) cout<<" ";
//     }
// }

// int* find_max(int *a, int n){
//     int *max = a;
//     for (int *p=a+1;p<a+n;p++){
//         if (*p>*max){
//             max = p;
//         }
//     }
//     return max;
// }

// int* copy_array(int *a, int n){
//     int *arr = new int [n];
//     for (int i=0;i<n;i++){
//         *(arr+i) = *(a+i); 
//     }
//     return arr;
// }

// int* count_evens(int *arr, int n, int *evens){
//     *evens=0;
//     for (int i=0;i<n;i++){
//         if (*(arr+i)%2==0) {
//             (*evens)++;
//         }
//     }
//     return evens;
// }

// int* generate_even_array(int *arr, int n, int *count){
//     count = count_evens(arr, n, count);
//     if (*count >0) {
//         int *res = new int[*count];
//         int cnt=0;
//         for (int i=0;i<n;i++){
//             if (arr[i]%2==0){
//                 res[cnt] = arr[i];
//                 cnt++;
//             }
//         }
//         return res;
//     }
//     return nullptr;
// }