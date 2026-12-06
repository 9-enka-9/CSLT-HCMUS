#include <stdio.h>
#define MAX 1000

int a[MAX][MAX];
float b[MAX][MAX];

int sohoanthien(int x)
{
    long long tonguoc = 1;

    if(x <= 1)
        return 0;

    for(int i = 2; i <= x / 2; i++)
    {
        if(x % i == 0)
            tonguoc += i;
    }

    return tonguoc == x;
}

void nhap(int a[][MAX], int m, int n)
{
    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            scanf("%d", &a[i][j]);
        }
    }
}

void xuat(int a[][MAX], int m, int n)
{
    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            printf("%d ", a[i][j]);
        }
        printf("\n");
    }
}

void nhapmatranthuc(float a[][MAX], int m, int n)
{
    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            scanf("%f", &a[i][j]);
        }
    }
}

void xuatmatranthuc(float a[][MAX], int m, int n)
{
    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            printf("%g ", a[i][j]);
        }
        printf("\n");
    }
}

void p333(int a[][MAX], int m, int n)
{
    int tong = 0, co = 0;

    printf("Cac so hoan hao trong ma tran: ");

    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            if(sohoanthien(a[i][j]))
            {
                printf("%d ", a[i][j]);
                tong += a[i][j];
                co = 1;
            }
        }
    }

    if(co == 0)
        printf("Khong co");

    printf("\nTong cac so hoan hao = %d\n", tong);
}


void p343(float a[][MAX], int m, int n)
{
    int demmax = 0, demmin = 0;

    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            int lon = 1, nho = 1;

            for(int x = i - 1; x <= i + 1; x++)
            {
                for(int y = j - 1; y <= j + 1; y++)
                {
                    if(x >= 0 && x < m && y >= 0 && y < n)
                    {
                        if(x != i || y != j)
                        {
                            if(a[i][j] <= a[x][y])
                                lon = 0;

                            if(a[i][j] >= a[x][y])
                                nho = 0;
                        }
                    }
                }
            }

            if(lon)
                demmax++;

            if(nho)
                demmin++;
        }
    }

    printf("So luong phan tu cuc dai: %d\n", demmax);
    printf("Cac phan tu cuc dai: ");

    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            int lon = 1;

            for(int x = i - 1; x <= i + 1; x++)
            {
                for(int y = j - 1; y <= j + 1; y++)
                {
                    if(x >= 0 && x < m && y >= 0 && y < n)
                    {
                        if(x != i || y != j)
                        {
                            if(a[i][j] <= a[x][y])
                                lon = 0;
                        }
                    }
                }
            }

            if(lon)
                printf("%g ", a[i][j]);
        }
    }

    if(demmax == 0)
        printf("Khong co");

    printf("\n");

    printf("So luong phan tu cuc tieu: %d\n", demmin);
    printf("Cac phan tu cuc tieu: ");

    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            int nho = 1;

            for(int x = i - 1; x <= i + 1; x++)
            {
                for(int y = j - 1; y <= j + 1; y++)
                {
                    if(x >= 0 && x < m && y >= 0 && y < n)
                    {
                        if(x != i || y != j)
                        {
                            if(a[i][j] >= a[x][y])
                                nho = 0;
                        }
                    }
                }
            }

            if(nho)
                printf("%g ", a[i][j]);
        }
    }

    if(demmin == 0)
        printf("Khong co");

    printf("\n");
}

void p363(float a[][MAX], int m, int n)
{
    int co = 0;

    printf("Cac cot tang dan la: ");

    for(int j = 0; j < n; j++)
    {
        int tang = 1;

        for(int i = 0; i < m - 1; i++)
        {
            if(a[i][j] >= a[i + 1][j])
            {
                tang = 0;
                break;
            }
        }

        if(tang)
        {
            printf("%d ", j);
            co++;
        }
    }

    if(co == 0)
        printf("Khong co cot nao tang dan");

    printf("\n");
}

int demchuso(int x)
{
    long long t = x;
    int dem = 0;

    if(t < 0)
        t = -t;

    if(t == 0)
        return 1;

    while(t != 0)
    {
        dem++;
        t /= 10;
    }

    return dem;
}

void p390(int a[][MAX], int m, int n)
{
    int dem[MAX], max = 0, co = 0;

    for(int j = 0; j < n; j++)
    {
        dem[j] = 0;

        for(int i = 0; i < m; i++)
        {
            dem[j] += demchuso(a[i][j]);
        }

        if(dem[j] > max)
            max = dem[j];
    }

    printf("Tong so chu so lon nhat trong mot cot: %d\n", max);
    printf("Cac cot co tong so chu so lon nhat la: ");

    for(int j = 0; j < n; j++)
    {
        if(dem[j] == max)
        {
            printf("%d ", j);
            co++;
        }
    }

    if(co == 0)
        printf("Khong co");

    printf("\n");
}

void p391(int a[][MAX], int m, int n)
{
    long long max;
    int dem = 0;

    if(m < 2 || n < 2)
    {
        printf("Khong ton tai ma tran con hop le!\n");
        return;
    }

    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            for(int x = i + 1; x < m; x++)
            {
                for(int y = j + 1; y < n; y++)
                {
                    if(i == 0 && j == 0 && x == m - 1 && y == n - 1)
                        continue;

                    long long tong = 0;

                    for(int k = i; k <= x; k++)
                    {
                        for(int l = j; l <= y; l++)
                        {
                            tong += a[k][l];
                        }
                    }

                    if(dem == 0 || tong > max)
                    {
                        max = tong;
                        dem = 1;
                    }
                    else if(tong == max)
                    {
                        dem++;
                    }
                }
            }
        }
    }

    if(dem == 0)
    {
        printf("Khong ton tai ma tran con hop le!\n");
        return;
    }
    printf("Tong cac phan tu lon nhat: %lld\n", max);
    printf("So luong ma tran con co tong lon nhat: %d\n", dem);

    int stt = 0;

    for(int i = 0; i < m; i++)
    {
        for(int j = 0; j < n; j++)
        {
            for(int x = i + 1; x < m; x++)
            {
                for(int y = j + 1; y < n; y++)
                {
                    if(i == 0 && j == 0 && x == m - 1 && y == n - 1)
                        continue;

                    long long tong = 0;

                    for(int k = i; k <= x; k++)
                    {
                        for(int l = j; l <= y; l++)
                        {
                            tong += a[k][l];
                        }
                    }

                    if(tong == max)
                    {
                        stt++;

                        printf("\nMa tran con thu %d:\n", stt);
                        printf("Vi tri bat dau: (%d, %d)\n", i, j);
                        printf("Vi tri ket thuc: (%d, %d)\n", x, y);
                        printf("Tong cac phan tu: %lld\n", tong);
                        printf("Noi dung ma tran con:\n");

                        for(int k = i; k <= x; k++)
                        {
                            for(int l = j; l <= y; l++)
                            {
                                printf("%d ", a[k][l]);
                            }
                            printf("\n");
                        }
                    }
                }
            }
        }
    }

}

int main()
{
    int m, n, chon;

    do
    {
        printf("Moi thay chon bai (333, 343, 363, 390, 391): ");
        scanf("%d", &chon);

        switch(chon)
        {
            case 333:
            {
                printf("\nDay la bai 333 - Tinh tong cac so hoan thien\n");

                printf("m la so hang cua ma tran.\n");
                printf("n la so cot cua ma tran.\n");
                printf("Moi thay nhap m, n: ");
                scanf("%d%d", &m, &n);

                if(m < 1 || m > MAX || n < 1 || n > MAX)
                {
                    printf("Kich thuoc ma tran khong hop le!");
                    break;
                }

                printf("Moi thay nhap ma tran so nguyen (%d hang, %d cot):\n", m, n);
                nhap(a, m, n);

                printf("Ma tran vua nhap:\n");
                xuat(a, m, n);

                p333(a, m, n);
                break;
            }

            case 343:
            {
                printf("\nDay la bai 343 - Dem so phan tu cuc tri\n");

                printf("m la so hang cua ma tran.\n");
                printf("n la so cot cua ma tran.\n");
                printf("Moi thay nhap m, n: ");
                scanf("%d%d", &m, &n);

                if(m < 1 || m > MAX || n < 1 || n > MAX)
                {
                    printf("Kich thuoc ma tran khong hop le!");
                    break;
                }

                printf("Moi thay nhap ma tran so thuc (%d hang, %d cot):\n", m, n);
                nhapmatranthuc(b, m, n);

                p343(b, m, n);
                break;
            }

            case 363:
            {
                printf("\nDay la bai 363 - Liet ke cac cot tang dan\n");

                printf("m la so hang cua ma tran.\n");
                printf("n la so cot cua ma tran.\n");
                printf("Moi thay nhap m, n: ");
                scanf("%d%d", &m, &n);

                if(m < 1 || m > MAX || n < 1 || n > MAX)
                {
                    printf("Kich thuoc ma tran khong hop le!\n");
                    break;
                }

                printf("Moi thay nhap ma tran so thuc (%d hang, %d cot):\n", m, n);
                nhapmatranthuc(b, m, n);

                p363(b, m, n);
                break;
            }
            case 390:
            {
                printf("\nDay la bai 390 - Liet ke cac cot co tong so chu so lon nhat\n");

                printf("m la so hang cua ma tran.\n");
                printf("n la so cot cua ma tran.\n");
                printf("Moi thay nhap m, n: ");
                scanf("%d%d", &m, &n);

                if(m < 1 || m > MAX || n < 1 || n > MAX)
                {
                    printf("Kich thuoc ma tran khong hop le!\n");
                    break;
                }

                printf("Moi thay nhap ma tran so nguyen (%d hang, %d cot):\n", m, n);
                nhap(a, m, n);

                p390(a, m, n);
                break;
            }

            case 391:
            {
                printf("\nDay la bai 391 - Tim ma tran con co tong cac phan tu lon nhat\n");

                printf("m la so hang cua ma tran.\n");
                printf("n la so cot cua ma tran.\n");
                printf("Moi thay nhap m, n: ");
                scanf("%d%d", &m, &n);

                if(m < 1 || m > MAX || n < 1 || n > MAX)
                {
                    printf("Kich thuoc ma tran khong hop le!\n");
                    break;
                }

                printf("Moi thay nhap ma tran so nguyen (%d hang, %d cot):\n", m, n);
                nhap(a, m, n);

                p391(a, m, n);
                break;
            }

            case 0:
                printf("\nKet thuc chuong trinh!");
                break;

            default:
                printf("\nBai khong hop le!\n");
        }

    } while(chon != 0);

    return 0;
}