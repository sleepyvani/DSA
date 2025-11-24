#pragma once
#include <bits/stdc++.h>
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif
using namespace std;

namespace HangSo {
    const string fileAdmin = "Admin.txt";
    const string fileBook = "Sach.txt";
    const string fileUser = "DocGia.txt";
    const string fileBorrow = "PhieuMuon.txt";
    const int attempLogin= 3;
    const int borrowDays = 7;
}
namespace MauSac {
#ifdef _WIN32
    inline void khoiTao() {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD dwMode = 0;
        GetConsoleMode(hOut, &dwMode);
        dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        SetConsoleMode(hOut, dwMode);
    }
#endif
    const string RESET = "\033[0m";
    const string XANH_LA = "\033[32m";
    const string XANH_DUONG = "\033[34m";
    const string VANG = "\033[33m";
    const string DO = "\033[31m";
    const string TIM = "\033[35m";
    const string CYAN = "\033[36m";
    const string DAM = "\033[1m";
}
class BanGhi {
    public:
        virtual ~BanGhi() = default;
        virtual string khoa() const = 0;
        virtual string xuatChuoi() const = 0; 
};
class Sach : public BanGhi {
    public:
        string khoa() const override { return _ma; }
        string xuatChuoi() const override {
            ostringstream os;
            os << _ma << '|' << _ten << '|' << _tacgia << '|' << _nxb << '|'
               << fixed << setprecision(2) << _gia << '|'
               << _namph << '|' << _sotrang << '|' << _ngaynhap << '|' << _tinhtrang;
            return os.str();
        }
        const string& ma() const { 
            return _ma; 
        }
        void setMa(const string& v) { 
            _ma=v; 
        }
        const string& ten() const { 
            return _ten; 
        }
        void setTen(const string& v) { 
            _ten=v; 
        }
        const string& tacgia() const { 
            return _tacgia; 
        }
        void setTacgia(const string& v) { 
            _tacgia=v; 
        }
        const string& nxb() const { 
            return _nxb; 
        }
        void setNxb(const string& v) { 
            _nxb=v; 
        }
        double gia() const { 
            return _gia; 
        }
        void setGia(double v) { 
            _gia=v; 
        }
        int namph() const { 
            return _namph; 
        }
        void setNamph(int v) { 
            _namph=v; 
        }
        int sotrang() const { 
            return _sotrang; 
        }
        void setSotrang(int v) { 
            _sotrang=v; 
        }
        const string& ngaynhap() const { 
            return _ngaynhap; 
        }
        void setNgaynhap(const string& v) { 
            _ngaynhap=v; 
        }
        int tinhtrang() const { 
            return _tinhtrang; 
        }
        void setTinhtrang(int v) { 
            _tinhtrang=v; 
        }
private:
        string _ma, _ten, _tacgia, _nxb, _ngaynhap;
        double _gia = 0.0;
        int _namph = 0, _sotrang = 0, _tinhtrang = 0;
};
class DocGia : public BanGhi {
    public:
        string khoa() const override { 
            return _ma; 
        }
        string xuatChuoi() const override { 
            return _ma + '|' + _hoten + '|' + _ngaydk; 
        }
        const string& ma() const { 
            return _ma; 
        }
        void setMa(const string& v) { 
            _ma=v; 
        }
        const string& hoten() const { 
            return _hoten; 
        }
        void setHoten(const string& v) { 
            _hoten=v; 
        }
        const string& ngaydk() const { 
            return _ngaydk; 
        }
        void setNgaydk(const string& v) { 
            _ngaydk=v; 
        }
    private:
        string _ma, _hoten, _ngaydk; 
};
class PhieuMuon : public BanGhi {
    public:
        string khoa() const override { return to_string(_sophieu); }
        string xuatChuoi() const override {
            ostringstream os;
            os << _sophieu << '|' << _madocgia << '|' << _masach << '|'
               << _ngaymuon << '|' << _ngayphaitra << '|' << _tinhtrang;
            return os.str();
        }
        int sophieu() const { 
            return _sophieu; 
        }
        void setSophieu(int v) { 
            _sophieu=v; 
        }
        const string& madocgia() const { 
            return _madocgia; 
        }
        void setMadocgia(const string& v) { 
            _madocgia=v; 
        }
        const string& masach() const { 
            return _masach; 
        }
        void setMasach(const string& v) {
            _masach=v; 
        }
        const string& ngaymuon() const { 
            return _ngaymuon; 
        }
        void setNgaymuon(const string& v) { 
            _ngaymuon=v; 
        }
        const string& ngayphaitra() const { 
            return _ngayphaitra; 
        }
        void setNgayphaitra(const string& v) { 
            _ngayphaitra=v; 
        }
        int tinhtrang() const { 
            return _tinhtrang; 
        }
        void setTinhtrang(int v) { 
            _tinhtrang=v; 
        }
private:
        int _sophieu = 0, _tinhtrang = 1;
        string _madocgia, _masach, _ngaymuon, _ngayphaitra;
};
namespace TachChuoi {
    static vector<string> tachBar(const string& s) {
        vector<string> v; string cur;
        for(char c: s){
            if(c=='|'){ v.push_back(cur); cur.clear(); }
            else cur.push_back(c);
        }
        v.push_back(cur);
        return v;
    }
}
struct ParserSach {
    static bool parse(const string& dong, Sach& out) {
        auto v = TachChuoi::tachBar(dong);
        if (v.size() != 9) return false;
        try {
            out.setMa(v[0]); out.setTen(v[1]); out.setTacgia(v[2]); out.setNxb(v[3]);
            out.setGia(stod(v[4])); out.setNamph(stoi(v[5])); out.setSotrang(stoi(v[6]));
            out.setNgaynhap(v[7]); out.setTinhtrang(stoi(v[8]));
            return true;
        } catch(...) { 
            return false; 
        }
    }
};
struct ParserDocGia {
    static bool parse(const string& dong, DocGia& out){
        auto v = TachChuoi::tachBar(dong);
        if (v.size() != 3) return false;
        out.setMa(v[0]); out.setHoten(v[1]); out.setNgaydk(v[2]);
        return true;
    }
};
struct ParserPhieu {
    static bool parse(const string& dong, PhieuMuon& out){
        auto v = TachChuoi::tachBar(dong);
        if (v.size() != 6) return false;
        try {
            out.setSophieu(stoi(v[0])); out.setMadocgia(v[1]); out.setMasach(v[2]);
            out.setNgaymuon(v[3]); out.setNgayphaitra(v[4]); out.setTinhtrang(stoi(v[5]));
            return true;
        } catch(...) { 
            return false; 
        }
    }
};
class Ngay {
    public:
        static string homNayYMD(){
        time_t t = time(nullptr);
        tm* pt = localtime(&t);
        char buf[16]; strftime(buf, sizeof(buf), "%Y-%m-%d", pt);
        return string(buf);
    }
    static bool parseYMD(const string& s, tm& out){
        if (s.size() != 10 || s[4]!='-' || s[7]!='-') return false;
        try {
            tm v{}; v.tm_isdst=-1;
            v.tm_year = stoi(s.substr(0,4)) - 1900;
            v.tm_mon  = stoi(s.substr(5,2)) - 1;
            v.tm_mday = stoi(s.substr(8,2));
            v.tm_hour = 12;
            out = v; return true;
        } catch(...) { 
            return false; 
        }
    }
    static string congNgayYMD(const string& ymd, int soNgay){
        tm v{};
        if(!parseYMD(ymd, v)) return ymd;
        time_t t = mktime(&v);
        t += (long long)soNgay*24*3600;
        tm* pt = localtime(&t);
        char buf[16]; strftime(buf, sizeof(buf), "%Y-%m-%d", pt);
        return string(buf);
    }
};
template <typename T, typename Parser>
class BangFile {
    public:
        void tai(const string& duongDan){
            _ds.clear();
            ifstream f(duongDan);
            string dong;
            while(getline(f, dong)){
                if(dong.empty()) continue;
                T r;
                if(Parser::parse(dong, r)) _ds.push_back(r);
            }
            sapXepTheoKhoa();
        }
        void ghiDe(const string& duongDan) const {
            ofstream f(duongDan, ios::trunc);
            for(const auto& r: _ds) f << r.xuatChuoi() << "\n";
        }
        void ghiNoi(const string& duongDan, const T& r) const {
            ofstream f(duongDan, ios::app);
            f << r.xuatChuoi() << "\n";
        }
        void sapXepTheoKhoa(){
            sort(_ds.begin(), _ds.end(),
                [](const T& a, const T& b){ return a.khoa() < b.khoa(); });
        }
        int timChiSoTheoKhoa(const string& k) const {
            auto it = lower_bound(_ds.begin(), _ds.end(), k,
                [](const T& r, const string& key){ return r.khoa() < key; });
            if(it!=_ds.end() && it->khoa()==k) return int(it - _ds.begin());
            return -1;
        }
        void chenSapXep(const T& r){
            auto it = lower_bound(_ds.begin(), _ds.end(), r.khoa(),
                [](const T& rec, const string& key){ return rec.khoa() < key; });
            _ds.insert(it, r);
        }
        vector<T>& duLieu() { 
            return _ds; 
        }
        const vector<T>& duLieu() const { 
            return _ds; 
        }
    private:
        vector<T> _ds;
};
class KhoSach {
    public:
        void tai() { 
            _bang.tai(HangSo::fileBook); 
        }
        void ghiDe() const { 
            _bang.ghiDe(HangSo::fileBook); 
        }
        void ghiNoi(const Sach& s) const { 
            _bang.ghiNoi(HangSo::fileBook, s); 
        }
        int  timTheoMa(const string& ma) const { 
            return _bang.timChiSoTheoKhoa(ma); 
        }
        void chen(const Sach& s) { 
            _bang.chenSapXep(s); 
        }
        vector<Sach>& ds() { 
            return _bang.duLieu(); 
        }
        const vector<Sach>& ds() const { 
            return _bang.duLieu(); 
        }
    private:
        BangFile<Sach, ParserSach> _bang;
};
class KhoDocGia {
    public:
        void tai() { 
            _bang.tai(HangSo::fileUser); 
        }
        int  timTheoMa(const string& ma) const { 
            return _bang.timChiSoTheoKhoa(ma);
         }
        const vector<DocGia>& ds() const { 
            return _bang.duLieu(); 
        }
    private:
        BangFile<DocGia, ParserDocGia> _bang;
};

class KhoPhieu {
    public:
        void tai() { 
            _bang.tai(HangSo::fileBorrow); 
        }
        void ghiDe() const { 
            _bang.ghiDe(HangSo::fileBorrow);
        }
        void ghiNoi(const PhieuMuon& p) const { 
            _bang.ghiNoi(HangSo::fileBorrow, p); 
        }
        int  timTheoSoPhieu(int so) const { 
            return _bang.timChiSoTheoKhoa(to_string(so)); 
        }
        int  soPhieuTiepTheo() const {
            const auto& v = _bang.duLieu();
            return v.empty()?1:v.back().sophieu()+1;
        }
        vector<PhieuMuon>& ds() { 
            return _bang.duLieu(); 
        }
        const vector<PhieuMuon>& ds() const { 
            return _bang.duLieu(); 
        }
private:
    BangFile<PhieuMuon, ParserPhieu> _bang;
};
class DangNhap {
    public:
        bool thucHien() {
#ifdef _WIN32
            MauSac::khoiTao();
#endif
            cout << MauSac::CYAN << MauSac::DAM;
            cout << "* * * * * * * * * * * * * * * * * * * * *\n";
            cout << " *          DANG NHAP HE THONG          *\n";
            cout << "* * * * * * * * * * * * * * * * * * * * *\n";
            cout << MauSac::RESET;
            string uFile, pFile;
            if(!docAdmin(uFile, pFile)){
                cout << MauSac::DO << "Khong doc duoc file: " << HangSo::fileAdmin << MauSac::RESET << "\n";
                return false;
            }
            for(int lan=1; lan<=HangSo::attempLogin; ++lan){
                cout << MauSac::VANG << "(Nhap ESC vao User/Password de thoat)" << MauSac::RESET << "\n";
                string u, p;
                cout << MauSac::XANH_DUONG;
                if (!nhapDongESC("User: ", u)) {
                    cout << MauSac::RESET;
                    return false;
                }
                cout << MauSac::RESET;
                cout << MauSac::XANH_DUONG;
                if (!nhapMatKhauESC("Password: ", p)) {
                    cout << MauSac::RESET;
                    return false;
                }
                cout << MauSac::RESET;
                if (u==uFile && p==pFile) {
                    cout << MauSac::XANH_LA << MauSac::DAM << "DANG NHAP THANH CONG!" << MauSac::RESET << "\n";
                    return true;
                }
                cout << MauSac::DO << "Sai thong tin. Con " << (HangSo::attempLogin - lan) << " lan thu." << MauSac::RESET << "\n";
            }
            cout << MauSac::DO << MauSac::DAM << "Vuot qua so lan cho phep. Thoat." << MauSac::RESET << "\n";
            return false;
        }
    private:
        static bool docAdmin(string& user, string& pass){
            ifstream f(HangSo::fileAdmin);
            return bool(f >> user >> pass);
        }
        static bool nhapDongESC(const string& nhac, string& out){
            cout << nhac << flush; out.clear();
            if (!getline(cin, out)) return false;
            if (out == "ESC") return false; 
            return true;
        }
        static bool nhapMatKhauESC(const string& nhac, string& out){
            cout << nhac << flush; out.clear();
#ifdef _WIN32
            HANDLE hStdin = GetStdHandle(STD_INPUT_HANDLE);
            DWORD mode;
            GetConsoleMode(hStdin, &mode);
            SetConsoleMode(hStdin, mode & ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT));
            
            char c;
            while(true){
                c = _getch();
                if(c == '\r' || c == '\n'){
                    break;
                } else if(c == '\b' || c == 127){
                    if(!out.empty()){
                        out.pop_back();
                        cout << "\b \b" << flush;
                    }
                } else if(c == 27){
                    SetConsoleMode(hStdin, mode);
                    return false;
                } else if(c == 0 || c == 224){
                    _getch();
                } else if(c >= 32 && c <= 126){
                    out.push_back(c);
                    cout << '*' << flush;
                }
            }
            SetConsoleMode(hStdin, mode);
            cout << "\n";
            if(out == "ESC") return false;
            return true;
#else
            struct termios oldt, newt;
            tcgetattr(STDIN_FILENO, &oldt);
            newt = oldt;
            newt.c_lflag &= ~(ECHO | ICANON);
            tcsetattr(STDIN_FILENO, TCSANOW, &newt);
            
            char c;
            while((c = getchar()) != '\n' && c != EOF){
                if(c == 127 || c == '\b'){
                    if(!out.empty()){
                        out.pop_back();
                        cout << "\b \b" << flush;
                    }
                } else if(c == 27){
                    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
                    return false;
                } else if(c >= 32 && c <= 126){
                    out.push_back(c);
                    cout << '*' << flush;
                }
            }
            cout << "\n";
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
            if(out == "ESC") return false;
            return true;
#endif
        }
};
class ThuVien {
public:
    ThuVien(KhoSach& ks, KhoDocGia& kd, KhoPhieu& kp)
        : _khoSach(ks), _khoDocGia(kd), _khoPhieu(kp) {}
    void hienThiSach() const {
        const auto& v = _khoSach.ds();
        if(v.empty()){ 
            cout << MauSac::VANG << "(Khong co sach)" << MauSac::RESET << "\n"; 
            return; 
        }
        cout << MauSac::CYAN << MauSac::DAM << "=== DANH SACH SACH ===" << MauSac::RESET << "\n";
        for(const auto& s: v){
            cout << MauSac::XANH_DUONG << s.ma() << MauSac::RESET << " | " 
                 << s.ten() << " | " << s.tacgia() << " | " << s.nxb()
                 << " | " << fixed << setprecision(2) << MauSac::VANG << s.gia() << MauSac::RESET
                 << " | " << s.namph() << " | " << s.sotrang()
                 << " | " << s.ngaynhap() << " | TT=" << MauSac::TIM << s.tinhtrang() << MauSac::RESET << "\n";
        }
    }
    bool themSach(Sach s){
        if(s.ma().empty()){ 
            cout << MauSac::DO << "Ma sach rong." << MauSac::RESET << "\n"; 
            return false; 
        }
        if(_khoSach.timTheoMa(s.ma())!=-1){
            cout << MauSac::DO << "Ma sach da ton tai." << MauSac::RESET << "\n"; 
            return false;
        }
        if(s.ngaynhap().empty()) s.setNgaynhap(Ngay::homNayYMD());
        s.setTinhtrang(0);
        _khoSach.chen(s);
        _khoSach.ghiNoi(s);  
        cout << MauSac::XANH_LA << "Them sach thanh cong." << MauSac::RESET << "\n";
        return true;
    }
    bool xoaSachTheoMa(const string& ma){
        int i = _khoSach.timTheoMa(ma);
        if(i==-1){ 
            cout << MauSac::DO << "Khong tim thay sach." << MauSac::RESET << "\n"; 
            return false; 
        }
        auto& ds = _khoSach.ds();
        if(ds[i].tinhtrang()!=0){
            cout << MauSac::DO << "Khong the xoa: sach dang duoc muon (TT!=0)." << MauSac::RESET << "\n";
            return false;
        }
        ds.erase(ds.begin()+i);
        _khoSach.ghiDe();
        cout << MauSac::XANH_LA << "Xoa thanh cong." << MauSac::RESET << "\n";
        return true;
    }
    void hienThiPhieu() const {
        const auto& v = _khoPhieu.ds();
        if(v.empty()){ 
            cout << MauSac::VANG << "(Khong co phieu muon)" << MauSac::RESET << "\n"; 
            return; 
        }
        cout << MauSac::CYAN << MauSac::DAM << "=== DANH SACH PHIEU MUON ===" << MauSac::RESET << "\n";
        for(const auto& p: v){
            cout << MauSac::TIM << '#' << p.sophieu() << MauSac::RESET
                 << " | DG=" << MauSac::XANH_DUONG << p.madocgia() << MauSac::RESET
                 << " | SACH=" << MauSac::XANH_DUONG << p.masach() << MauSac::RESET
                 << " | " << p.ngaymuon() << " -> " << p.ngayphaitra()
                 << " | TT=" << MauSac::TIM << p.tinhtrang() << MauSac::RESET << "\n";
        }
    }
    bool muonSach(const string& maSach, const string& maDocGia){
        int is = _khoSach.timTheoMa(maSach);
        if(is==-1){ 
            cout << MauSac::DO << "Khong tim thay sach." << MauSac::RESET << "\n"; 
            return false; 
        }
        auto& dsS = _khoSach.ds();
        if(dsS[is].tinhtrang()!=0){ 
            cout << MauSac::DO << "Sach dang duoc muon." << MauSac::RESET << "\n"; 
            return false; 
        }
        if(_khoDocGia.timTheoMa(maDocGia)==-1){
            cout << MauSac::DO << "Doc gia khong ton tai." << MauSac::RESET << "\n"; 
            return false;
        }

        int sp = _khoPhieu.soPhieuTiepTheo();
        string ngayMuon = Ngay::homNayYMD();
        string ngayTra  = Ngay::congNgayYMD(ngayMuon, HangSo::borrowDays);

        PhieuMuon p;
        p.setSophieu(sp);
        p.setMadocgia(maDocGia);
        p.setMasach(maSach);
        p.setNgaymuon(ngayMuon);
        p.setNgayphaitra(ngayTra);
        p.setTinhtrang(1);

        dsS[is].setTinhtrang(sp);
        _khoSach.ghiDe();
        _khoPhieu.ds().push_back(p);
        _khoPhieu.ghiNoi(p); 
        cout << MauSac::XANH_LA << "Tao phieu muon #" << MauSac::TIM << sp << MauSac::XANH_LA << " thanh cong." << MauSac::RESET << "\n";
        return true;
    }
    bool traSach(int soPhieu){
        int ip = _khoPhieu.timTheoSoPhieu(soPhieu);
        if(ip==-1){ 
            cout << MauSac::DO << "Khong tim thay phieu muon." << MauSac::RESET << "\n"; 
            return false; 
        }
        auto& dsP = _khoPhieu.ds();
        if(dsP[ip].tinhtrang()==0){ 
            cout << MauSac::DO << "Phieu da tra truoc do." << MauSac::RESET << "\n"; 
            return false; 
        }
        dsP[ip].setTinhtrang(0);
        int is = _khoSach.timTheoMa(dsP[ip].masach());
        if(is!=-1) _khoSach.ds()[is].setTinhtrang(0);
        _khoSach.ghiDe();
        _khoPhieu.ghiDe();
        cout << MauSac::XANH_LA << "Tra sach thanh cong." << MauSac::RESET << "\n";
        return true;
    }
private:
    KhoSach&  _khoSach;
    KhoDocGia& _khoDocGia;
    KhoPhieu& _khoPhieu;
};
namespace Nhap {
    inline bool nhapDong(const string& nhac, string& out){
        cout << nhac << flush;
        return static_cast<bool>(getline(cin, out));
    }
    inline bool nhapInt(const string& nhac, int& out){
        string line;
        cout << nhac << flush;
        if (!getline(cin, line)) return false;
        try {
            size_t idx=0; long long v = stoll(line, &idx, 10);
            while (idx<line.size() && isspace(static_cast<unsigned char>(line[idx]))) idx++;
            if (idx!=line.size()) return false;
            out = static_cast<int>(v);
            return true;
        } catch(...) { 
            return false; 
        }
    }
    inline bool nhapDouble(const string& nhac, double& out){
        string line;
        cout << nhac << flush;
        if (!getline(cin, line)) return false;
        try {
            size_t idx=0; double v = stod(line, &idx);
            while (idx<line.size() && isspace(static_cast<unsigned char>(line[idx]))) idx++;
            if (idx!=line.size()) return false;
            out = v; return true;
        } catch(...) { 
            return false; 
        }
    }
}