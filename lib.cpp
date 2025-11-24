#include "lib.hpp"
using namespace std;
static int menuChinh(){
    cout << "\n" << MauSac::CYAN << MauSac::DAM << "=== MENU CHINH ===" << MauSac::RESET << "\n";
    cout << MauSac::XANH_DUONG << "1. Quan ly sach" << MauSac::RESET << "\n";
    cout << MauSac::XANH_DUONG << "2. Quan ly phieu muon" << MauSac::RESET << "\n";
    cout << MauSac::DO << "0. Thoat" << MauSac::RESET << "\n";
    int c;
    cout << MauSac::VANG;
    if(!Nhap::nhapInt("Chon: ", c)) {
        cout << MauSac::RESET;
        return -1;
    }
    cout << MauSac::RESET;
    return c;
}
static int menuSach(){
    cout << "\n" << MauSac::CYAN << MauSac::DAM << "--- Quan ly sach ---" << MauSac::RESET << "\n";
    cout << MauSac::XANH_DUONG << "1. Hien thi danh sach sach" << MauSac::RESET << "\n";
    cout << MauSac::XANH_DUONG << "2. Them sach" << MauSac::RESET << "\n";
    cout << MauSac::XANH_DUONG << "3. Xoa sach" << MauSac::RESET << "\n";
    cout << MauSac::VANG << "9. Quay lai" << MauSac::RESET << "\n";
    int c;
    cout << MauSac::VANG;
    if(!Nhap::nhapInt("Chon: ", c)) {
        cout << MauSac::RESET;
        return -1;
    }
    cout << MauSac::RESET;
    return c;
}
static int menuPhieu(){
    cout << "\n" << MauSac::CYAN << MauSac::DAM << "--- Quan ly phieu muon ---" << MauSac::RESET << "\n";
    cout << MauSac::XANH_DUONG << "1. Hien thi cac phieu muon" << MauSac::RESET << "\n";
    cout << MauSac::XANH_DUONG << "2. Muon sach" << MauSac::RESET << "\n";
    cout << MauSac::XANH_DUONG << "3. Tra sach" << MauSac::RESET << "\n";
    cout << MauSac::VANG << "9. Quay lai" << MauSac::RESET << "\n";
    int c;
    cout << MauSac::VANG;
    if(!Nhap::nhapInt("Chon: ", c)) {
        cout << MauSac::RESET;
        return -1;
    }
    cout << MauSac::RESET;
    return c;
}
int main(){
    KhoSach  ks; ks.tai();
    KhoDocGia kd; kd.tai();
    KhoPhieu kp; kp.tai();
    DangNhap dn;
    if(!dn.thucHien()) return 0;
    ThuVien tv(ks, kd, kp);
    while(true){
        int c = menuChinh();
        if(c==0){ 
            cout << MauSac::XANH_LA << MauSac::DAM << "Tam biet!" << MauSac::RESET << "\n"; 
            break; 
        }
        if(c==1){
            while(true){
                int m = menuSach();
                if(m==9) break;
                if(m==1){
                    tv.hienThiSach();
                } else if(m==2){
                    Sach s; string str;

                    if(!Nhap::nhapDong("Ma sach: ", str)) continue; s.setMa(str);
                    if(!Nhap::nhapDong("Ten sach: ", str)) continue; s.setTen(str);
                    if(!Nhap::nhapDong("Tac gia: ", str)) continue; s.setTacgia(str);
                    if(!Nhap::nhapDong("Nha XB: ", str)) continue; s.setNxb(str);

                    double gia;
                    if(!Nhap::nhapDouble("Gia ban: ", gia)){ 
                        cout << MauSac::DO << "Gia khong hop le." << MauSac::RESET << "\n"; 
                        continue; 
                    }
                    s.setGia(gia);

                    int nam;
                    if(!Nhap::nhapInt("Nam phat hanh: ", nam)){ 
                        cout << MauSac::DO << "Nam khong hop le." << MauSac::RESET << "\n"; 
                        continue; 
                    }
                    s.setNamph(nam);

                    int st;
                    if(!Nhap::nhapInt("So trang: ", st)){ 
                        cout << MauSac::DO << "So trang khong hop le." << MauSac::RESET << "\n"; 
                        continue; 
                    }
                    s.setSotrang(st);

                    s.setNgaynhap(Ngay::homNayYMD());
                    tv.themSach(s);
                } else if(m==3){
                    string ma; if(!Nhap::nhapDong("Nhap ma sach: ", ma)) continue;
                    tv.xoaSachTheoMa(ma);
                } else {
                    cout << MauSac::DO << "Lua chon khong hop le." << MauSac::RESET << "\n";
                }
            }
        } else if(c==2){
            while(true){
                int m = menuPhieu();
                if(m==9) break;
                if(m==1){
                    tv.hienThiPhieu();
                } else if(m==2){
                    string ms, mdg;
                    if(!Nhap::nhapDong("Ma sach: ", ms)) continue;
                    if(!Nhap::nhapDong("Ma doc gia: ", mdg)) continue;
                    tv.muonSach(ms, mdg);
                } else if(m==3){
                    int sp; 
                    if(!Nhap::nhapInt("Nhap so phieu muon: ", sp)){ 
                        cout << MauSac::DO << "So khong hop le." << MauSac::RESET << "\n"; 
                        continue; 
                    }
                    tv.traSach(sp);
                } else {
                    cout << MauSac::DO << "Lua chon khong hop le." << MauSac::RESET << "\n";
                }
            }
        } else {
            cout << MauSac::DO << "Lua chon khong hop le." << MauSac::RESET << "\n";
        }
    }
    return 0;
}
