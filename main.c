#include <stdio.h>
#include <string.h>

typedef struct
{
    int maSach;
    char tenSach[50];
    int soLuong;
    float giaBan;
} DauSach;

void xoaXuongDong(char s[])
{
    size_t len = strlen(s);
    if (len > 0 && s[len - 1] == '\n')
        s[len - 1] = '\0';
}

void xoaBoDem()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

int timTheoMa(DauSach ds[], int n, int ma)
{
    for (int i = 0; i < n; i++)
    {
        if (ds[i].maSach == ma)
            return i;
    }
    return -1;
}

void inTieuDe()
{
    printf("%-8s %-30s %-10s %-15s %-15s\n", "Ma", "Ten dau sach", "So luong", "Gia ban", "Thanh tien");
}

void inMotDauSach(DauSach s)
{
    float thanhTien = s.soLuong * s.giaBan;
    printf("%-8d %-30s %-10d %-15.2f %-15.2f\n", s.maSach, s.tenSach, s.soLuong, s.giaBan, thanhTien);
}

int themDauSach(DauSach ds[], int n)
{
    DauSach s;
    printf("Nhap ma dau sach: ");
    scanf("%d", &s.maSach);
    xoaBoDem();
    if (timTheoMa(ds, n, s.maSach) != -1)
    {
        printf("Ma dau sach da ton tai\n");
        return n;
    }
    do
    {
        printf("Nhap ten dau sach: ");
        fgets(s.tenSach, sizeof(s.tenSach), stdin);
        xoaXuongDong(s.tenSach);
        if (strlen(s.tenSach) == 0)
            printf("Ten dau sach khong duoc de trong\n");
    } while (strlen(s.tenSach) == 0);
    do
    {
        printf("Nhap so luong (>= 0): ");
        scanf("%d", &s.soLuong);
        xoaBoDem();
        if (s.soLuong < 0)
            printf("So luong khong hop le, vui long nhap lai\n");
    } while (s.soLuong < 0);
    do
    {
        printf("Nhap gia ban (> 0): ");
        scanf("%f", &s.giaBan);
        xoaBoDem();
        if (s.giaBan <= 0)
            printf("Gia ban khong hop le, vui long nhap lai\n");
    } while (s.giaBan <= 0);
    ds[n] = s;
    n++;
    printf("Them dau sach thanh cong\n");
    return n;
}

void hienThiDanhSach(DauSach ds[], int n)
{
    if (n == 0)
    {
        printf("Danh sach rong\n");
        return;
    }
    inTieuDe();
    for (int i = 0; i < n; i++)
    {
        inMotDauSach(ds[i]);
    }
}

void capNhatDauSach(DauSach ds[], int n)
{
    if (n == 0)
    {
        printf("Danh sach rong\n");
        return;
    }
    int ma;
    printf("Nhap ma dau sach can cap nhat: ");
    scanf("%d", &ma);
    xoaBoDem();
    int pos = timTheoMa(ds, n, ma);
    if (pos == -1)
    {
        printf("Khong tim thay dau sach\n");
        return;
    }
    do
    {
        printf("Nhap ten dau sach moi: ");
        fgets(ds[pos].tenSach, sizeof(ds[pos].tenSach), stdin);
        xoaXuongDong(ds[pos].tenSach);
        if (strlen(ds[pos].tenSach) == 0)
            printf("Ten dau sach khong duoc de trong\n");
    } while (strlen(ds[pos].tenSach) == 0);
    do
    {
        printf("Nhap so luong moi (>= 0): ");
        scanf("%d", &ds[pos].soLuong);
        xoaBoDem();
        if (ds[pos].soLuong < 0)
            printf("So luong khong hop le, vui long nhap lai\n");
    } while (ds[pos].soLuong < 0);
    do
    {
        printf("Nhap gia ban moi (> 0): ");
        scanf("%f", &ds[pos].giaBan);
        xoaBoDem();
        if (ds[pos].giaBan <= 0)
            printf("Gia ban khong hop le, vui long nhap lai\n");
    } while (ds[pos].giaBan <= 0);
    printf("Cap nhat thanh cong\n");
}

int xoaDauSach(DauSach ds[], int n)
{
    if (n == 0)
    {
        printf("Danh sach rong\n");
        return n;
    }
    int ma;
    printf("Nhap ma dau sach can xoa: ");
    scanf("%d", &ma);
    xoaBoDem();
    int pos = timTheoMa(ds, n, ma);
    if (pos == -1)
    {
        printf("Khong tim thay dau sach\n");
        return n;
    }
    for (int i = pos; i < n - 1; i++)
    {
        ds[i] = ds[i + 1];
    }
    n--;
    printf("Xoa thanh cong\n");
    return n;
}

void timDauSachTheoTen(DauSach ds[], int n)
{
    if (n == 0)
    {
        printf("Danh sach rong");
        return;
    }
    int ten;
    printf("Nhap dau danh sach theo ten");
    scanf("%d", &ten);
    int pos = timtheoTen(ds, n, ten);
    if (pos == -1)
    {
        printf("Khong tim thay dau sach");
        return n;
    }
}

void thongKeKhoHang(DauSach ds[], int n)
{
    if (n == 0)
    {
        printf("Danh sach rong\n");
        return;
    }
    double tongGiaTri = 0;
    for (int i = 0; i < n; i++)
    {
        tongGiaTri += (double)ds[i].soLuong * ds[i].giaBan;
    }
    printf("Tong gia tri kho: %.2lf\n", tongGiaTri);
}

int main()
{
    DauSach ds[50];
    int n = 0;
    int chon;
    do
    {
        printf("\n===== QUAN LY DAU SACH =====\n");
        printf("1. Them dau sach\n");
        printf("2. Hien thi danh sach dau sach\n");
        printf("3. Cap nhat dau sach theo ma\n");
        printf("4. Xoa dau sach theo ma\n");
        printf("5. Tim dau sach theo ten\n");
        printf("6. Thong ke kho hang\n");
        printf("0. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &chon);
        xoaBoDem();
        switch (chon)
        {
        case 1:
            n = themDauSach(ds, n);
            break;
        case 2:
            hienThiDanhSach(ds, n);
            break;
        case 3:
            capNhatDauSach(ds, n);
            break;
        case 4:
            n = xoaDauSach(ds, n);
            break;
        case 5:
            timDauSachTheoTen(ds, n);
            break;
        case 6:
            thongKeKhoHang(ds, n);
            break;
        case 0:
            printf("Tam biet!\n");
            break;
        default:
            printf("Lua chon khong hop le\n");
            break;
        }
    } while (chon != 0);
    return 0;
}