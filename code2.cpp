#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib> // D?ng cho atoi v? atof
#include <iomanip> 
#include <ctime>
using namespace std;

bool laNamNhuan(int nam) {
    return (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
}
bool kiemTraNgayHopLe(const string& ngay) {
    if (ngay.length() != 10) return false; 
    if (ngay[2] != '/' || ngay[5] != '/') return false;

    int ngayInt = atoi(ngay.substr(0, 2).c_str());
    int thangInt = atoi(ngay.substr(3, 2).c_str());
    int namInt = atoi(ngay.substr(6, 4).c_str());

    if (thangInt < 1 || thangInt > 12) return false;
    if (ngayInt < 1) return false;

    int ngayTrongThang[] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
    if (laNamNhuan(namInt)) ngayTrongThang[1] = 29;
    if (ngayInt > ngayTrongThang[thangInt - 1]) return false;

    return true;
}
bool nhoHonNgayHienTai(const string& ngay) {
    // T?ch ng?y, th?ng, nam tu chuoi
    int d = atoi(ngay.substr(0, 2).c_str());
    int m = atoi(ngay.substr(3, 2).c_str());
    int y = atoi(ngay.substr(6, 4).c_str());
    // Lay thoi gian hien tai
    time_t now = time(0);
    tm *ltm = localtime(&now);
    int ngayHT = ltm->tm_mday;
    int thangHT = ltm->tm_mon + 1; 
    int namHT = ltm->tm_year + 1900;
    // So s?nh logic ng?y sinh < ng?y hien tai
    if (y < namHT) return true;
    if (y == namHT && m < thangHT) return true;
    if (y == namHT && m == thangHT && d < ngayHT) return true;
    return false;
}
// ==================== LOP NGUOI ====================
class Nguoi {
private:
    string hoten, ngsinh, gtinh, cccd, sdt;
public:
    Nguoi() {}
    Nguoi(string hoten, string ngsinh, string gtinh, string cccd, string sdt) {
        this->hoten = hoten;
        this->ngsinh = ngsinh;
        this->gtinh = gtinh;
        this->cccd = cccd;
        this->sdt = sdt;
    }

    string gethoten() const { return hoten; }
    string getngsinh() const { return ngsinh; }
    string getgtinh() const { return gtinh; }
    string getcccd() const { return cccd; }
    string getsdt() const { return sdt; }

    void sethoten(string ht) { hoten = ht; }
    void setngsinh(string ns) { ngsinh = ns; }
    void setgtinh(string gt) { gtinh = gt; }
    void setcccd(string c) { cccd = c; }
    void setsdt(string s) { sdt = s; }

    virtual void nhap() {
        cout << "Nhap ho va ten: "; getline(cin, hoten);
        do {
            cout << "Nhap ngay sinh (dd/mm/yyyy): ";
            getline(cin, ngsinh);

            if (!kiemTraNgayHopLe(ngsinh))
                cout << "Ngay sinh khong hop le! Vui long nhap lai.(V? du: 01/01/2000)\n";
            else if (!nhoHonNgayHienTai(ngsinh))
                cout << "Ngay sinh phai nho hon ngay hien tai! Hay nhap lai.(V? du: 01/01/2000)\n";

        } while (!kiemTraNgayHopLe(ngsinh) || !nhoHonNgayHienTai(ngsinh));
// 1. Nhap Gioi Tinh
        do {
            cout << "Nhap gioi tinh (Nam/Nu): ";
            getline(cin, gtinh);
            if (gtinh != "Nam" && gtinh != "Nu" && gtinh != "nam" && gtinh != "nu")
                cout << "Gioi tinh chi duoc nhap 'Nam' hoac 'Nu'!\n";
        } while (gtinh != "Nam" && gtinh != "Nu" && gtinh != "nam" && gtinh != "nu");
        
// 2. Nhap CCCD
        bool cccdHopLe;
        do {
            cout << "Nhap can cuoc cong dan (12 so): ";
            getline(cin, cccd);
            cccdHopLe = true;
            
            if (cccd.length() != 12) {
                cout << "CCCD phai co dung 12 ky tu!\n";
                cccdHopLe = false;
            } else {
                for (size_t i = 0; i < cccd.length(); ++i) {
                    if (!isdigit(cccd[i])) {
                        cccdHopLe = false;
                        cout << "CCCD chi duoc chua chu so (0-9)!\n";
                        break;
                    }
                }
            }
        } while (!cccdHopLe);
        
// 3. Nhap SDT
        bool sdtHopLe;
        do {
            cout << "Nhap so dien thoai (10 so): ";
            getline(cin, sdt);
            sdtHopLe = true;
            
            if (sdt.length() != 10) {
                cout << "So dien thoai phai co dung 10 ky tu!\n";
                sdtHopLe = false;
            } else {
                for (size_t i = 0; i < sdt.length(); ++i) {
                    if (!isdigit(sdt[i])) {
                        sdtHopLe = false;
                        cout << "So dien thoai chi duoc chua chu so (0-9)!\n";
                        break;
                    }
                }
            }
        } while (!sdtHopLe);
    }
    virtual void xuat() const {
        cout << " | Ho va ten: " << hoten
             << " | Ngay sinh: " << ngsinh
             << " | Gioi tinh: " << gtinh
             << " | CCCD: " << cccd
             << " | SDT: " << sdt;
    }

    virtual ~Nguoi() {}
};

// ==================== LOP KH?CH H?NG ====================
class KhachHang : public Nguoi {
private:
    string makh, email, diachi;
public:
    KhachHang() : Nguoi() {}
    KhachHang(string hoten, string ngsinh, string gtinh, string cccd, string sdt,
              string makh, string email, string diachi)
        : Nguoi(hoten, ngsinh, gtinh, cccd, sdt) {
        this->makh = makh;
        this->email = email;
        this->diachi = diachi;
    }
    
    string getmakh() const { return makh; }
    string getemail() const { return email; }
    string getdiachi() const { return diachi; }

    void setmakh(const string &m) { makh = m; }
    void setemail(const string &e) { email = e; }
    void setdiachi(const string &d) { diachi = d; }

    void nhap() {
        Nguoi::nhap();
        cout << "Nhap email: "; getline(cin, email);
        cout << "Nhap dia chi: "; getline(cin, diachi);
    }

    void xuat() const {
        Nguoi::xuat();
        cout << " | Ma KH: " << makh
             << " | Email: " << email
             << " | Dia chi: " << diachi << endl;
    }

    friend ofstream& operator<<(ofstream& out, const KhachHang& k);
    friend ifstream& operator>>(ifstream& in, KhachHang& k);
};

ofstream& operator<<(ofstream& out, const KhachHang& k) {
    out << k.gethoten() << ","
        << k.getngsinh() << ","
        << k.getgtinh() << ","
        << k.getcccd() << ","
        << k.getsdt() << ","
        << k.makh << ","
        << k.email << ","
        << k.diachi << "\n";
    return out;
}

ifstream& operator>>(ifstream& in, KhachHang& k) {
    string line;
    if (!getline(in, line)) return in;
    if (line.size() == 0) return in;

    stringstream ss(line);
    string hoten, ngsinh, gtinh, cccd, sdt, makh, email, diachi;

    getline(ss, hoten, ',');
    getline(ss, ngsinh, ',');
    getline(ss, gtinh, ',');
    getline(ss, cccd, ',');
    getline(ss, sdt, ',');
    getline(ss, makh, ',');
    getline(ss, email, ',');
    getline(ss, diachi);

    k.sethoten(hoten);
    k.setngsinh(ngsinh);
    k.setgtinh(gtinh);
    k.setcccd(cccd);
    k.setsdt(sdt);
    k.makh = makh;
    k.email = email;
    k.diachi = diachi;
    return in;
}

// ==================== LOP NH?N VI?N ====================
class NhanVien : public Nguoi {
private:
    string manv, chucvu;
    double luongcb, phucap;
public:
    NhanVien() : Nguoi() { luongcb = 0; phucap = 0; }
    NhanVien(string hoten, string ngsinh, string gtinh, string cccd, string sdt,
             string manv, string chucvu, double luongcb, double phucap)
        : Nguoi(hoten, ngsinh, gtinh, cccd, sdt) {
        this->manv = manv;
        this->chucvu = chucvu;
        this->luongcb = luongcb;
        this->phucap = phucap;
    }

    string getmanv() const { return manv; }
    string getchucvu() const { return chucvu; }
    double getluongcb() const { return luongcb; }
    double getphucap() const { return phucap; }

    void setmanv(const string &m) { manv = m; }
    void setchucvu(const string &c) { chucvu = c; }
    void setluongcb(double l) { luongcb = l; }
    void setphucap(double p) { phucap = p; }

    void nhap() {
        Nguoi::nhap();
       // cout << "Nhap ma nhan vien: "; getline(cin, manv);
        cout << "Nhap chuc vu: "; getline(cin, chucvu);
        cout << "Nhap luong co ban: "; cin >> luongcb;
        cout << "Nhap phu cap: "; cin >> phucap;
        cin.ignore();
    }

    void xuat() const {
        Nguoi::xuat();
        cout << " | Ma NV: " << manv
             << " | Chuc vu: " << chucvu
             << " | Luong CB: " << luongcb
             << " | Phu cap: " << phucap << endl;
    }

    friend ofstream& operator<<(ofstream& out, const NhanVien& n);
    friend ifstream& operator>>(ifstream& in, NhanVien& n);
};

ofstream& operator<<(ofstream& out, const NhanVien& n) {
    out << n.gethoten() << ","
        << n.getngsinh() << ","
        << n.getgtinh() << ","
        << n.getcccd() << ","
        << n.getsdt() << ","
        << n.manv << ","
        << n.chucvu << ","
        << n.luongcb << ","
        << n.phucap << "\n";
    return out;
}

ifstream& operator>>(ifstream& in, NhanVien& n) {
    string line;
    if (!getline(in, line)) return in;
    if (line.size() == 0) return in;

    stringstream ss(line);
    string hoten, ngsinh, gtinh, cccd, sdt, manv, chucvu;
    string luongcb_s, phucap_s;

    getline(ss, hoten, ',');
    getline(ss, ngsinh, ',');
    getline(ss, gtinh, ',');
    getline(ss, cccd, ',');
    getline(ss, sdt, ',');
    getline(ss, manv, ',');
    getline(ss, chucvu, ',');
    getline(ss, luongcb_s, ',');
    getline(ss, phucap_s);

    n.sethoten(hoten);
    n.setngsinh(ngsinh);
    n.setgtinh(gtinh);
    n.setcccd(cccd);
    n.setsdt(sdt);
    n.manv = manv;
    n.chucvu = chucvu;
    n.luongcb = atof(luongcb_s.c_str());
    n.phucap = atof(phucap_s.c_str());
    return in;
}

// ==================== LOP TOUR  ====================
class Tour {
private:
    string matour, tentour, diadiem;
    string ngaykhoihanh, ngayketthuc;
    double gia;
public:
    Tour() {gia = 0; }

    string getmatour() const { return matour; }
    string gettentour() const { return tentour; }
    string getdiadiem() const { return diadiem; }
    string getngaykhoihanh() const { return ngaykhoihanh; }
    string getngayketthuc() const { return ngayketthuc; }
    double getgia() const { return gia; }
    
    void setmatour(const string &m) { matour = m; }

    void nhap() {
        cout << "Nhap ten tour: "; getline(cin, tentour);
        cout << "Nhap dia diem: "; getline(cin, diadiem);
        bool ngay_thoa_man = false;

        // V?ng l?p l?n: L?p l?i cho d?n khi c? 2 ng?y d?u h?p l? V? ng?y k?t th?c >= ng?y kh?i h?nh
        do {
            // 1. Nh?p v? ki?m tra Ng?y Kh?i H?nh
            do {
                cout << "Nhap ngay khoi hanh (dd/mm/yyyy): ";
                getline(cin, ngaykhoihanh);
                if (!kiemTraNgayHopLe(ngaykhoihanh))
                    cout << "Ngay khoi hanh khong hop le! Vui long nhap lai.\n";
            } while (!kiemTraNgayHopLe(ngaykhoihanh));

            // 2. Nh?p v? ki?m tra Ng?y K?t Th?c (?? S?A L?I CH?NH T?)
            do {
                cout << "Nhap ngay ket thuc (dd/mm/yyyy): ";
                getline(cin, ngayketthuc); // <--- S?A: d?ng ngayketthuc
                if (!kiemTraNgayHopLe(ngayketthuc)) // <--- S?A: d?ng ngayketthuc
                    cout << "Ngay ket thuc khong hop le! Vui long nhap lai.\n";
            } while (!kiemTraNgayHopLe(ngayketthuc)); // <--- S?A: d?ng ngayketthuc

            // 3. Chuy?n d?i chu?i ng?y sang s? d? so s?nh
            int ngayKH = atoi(ngaykhoihanh.substr(0, 2).c_str());
            int thangKH = atoi(ngaykhoihanh.substr(3, 2).c_str());
            int namKH = atoi(ngaykhoihanh.substr(6, 4).c_str());

            int ngayKT = atoi(ngayketthuc.substr(0, 2).c_str()); // <--- S?A: d?ng ngayketthuc
            int thangKT = atoi(ngayketthuc.substr(3, 2).c_str()); // <--- S?A: d?ng ngayketthuc
            int namKT = atoi(ngayketthuc.substr(6, 4).c_str()); // <--- S?A: d?ng ngayketthuc

            // 4. So s?nh Ng?y K?t Th?c >= Ng?y Kh?i H?nh
            if (namKT > namKH ||
                (namKT == namKH && thangKT > thangKH) ||
                (namKT == namKH && thangKT == thangKH && ngayKT >= ngayKH))
            {
                ngay_thoa_man = true; // ?i?u ki?n h?p l?, tho?t kh?i v?ng l?p l?n
            } else {
                cout << "\n**LOI! Ngay ket thuc phai SAU hoac TRUNG voi ngay khoi hanh.** Vui long nhap lai ca hai ngay.\n\n";
            }

        } while (!ngay_thoa_man);
            cout << "Gia/nguoi (vnd): "; cin >> gia; cin.ignore();

    }

        
    void xuat() const {
        cout << " | Ma tour: " << matour
             << " | Ten tour: " << tentour
             << " | Dia diem: " << diadiem
             << " | Ngay khoi hanh: " << ngaykhoihanh
             << " | Ngay ket thuc: " << ngayketthuc
             << " | Gia/nguoi: " << fixed << setprecision(0) << gia << " vnd" << endl;
    }


    friend ofstream& operator<<(ofstream& out, const Tour& t);
    friend ifstream& operator>>(ifstream& in, Tour& t);
};

ofstream& operator<<(ofstream& out, const Tour& t) {
    out << t.matour << ","
        << t.tentour << ","
        << t.diadiem << ","
        << t.ngaykhoihanh << ","
        << t.ngayketthuc << ","
        << t.gia << "\n";
    return out;
}

ifstream& operator>>(ifstream& in, Tour& t) {
    string line;
    if (!getline(in, line)) return in;
    if (line.size() == 0) return in;

    stringstream ss(line);
    string gia_s; 

    getline(ss, t.matour, ',');
    getline(ss, t.tentour, ',');
    getline(ss, t.diadiem, ',');
    getline(ss, t.ngaykhoihanh, ',');
    getline(ss, t.ngayketthuc, ',');
    getline(ss, gia_s); 

    t.gia = atof(gia_s.c_str());
    return in;
}

// ==================== LOP H?A ?ON  ====================
class HoaDon {
private:
    string mahd, makh, matour, ngaylap;
    int songuoi;
    double tongtien;
public:
    HoaDon() { tongtien = 0; songuoi = 0; }
    HoaDon(string mahd, string makh, string matour, string ngaylap, int songuoi, double tongtien) {
        this->mahd = mahd;
        this->makh = makh;
        this->matour = matour;
        this->ngaylap=ngaylap;
        this->songuoi = songuoi;
        this->tongtien = tongtien;
    }

    string getmahd() const { return mahd; }
    string getmakh() const { return makh; }
    string getmatour() const { return matour; }
    string getngaylap() const { return ngaylap; }
    int getsonguoi() const { return songuoi; }
    double gettongtien() const { return tongtien; }

    void setTongTien(double t) { tongtien = t; } // Setter d? t?nh to?n ? h?m ngo?i
    void setmahd(const string &m) { mahd = m; }

    void nhap() {
        cout << "Nhap ma khach hang: "; getline(cin, makh);
        cout << "Nhap ma tour: "; getline(cin, matour);
        do {
            cout << "Nhap ngay lap hoa don (dd/mm/yyyy): ";
            getline(cin, ngaylap);

            if (!kiemTraNgayHopLe(ngaylap))
                cout << "Ngay lap khong hop le! Vui long nhap lai.(V? du: 01/01/2000)\n";
            else if (!nhoHonNgayHienTai(ngaylap))
                cout << "Ngay lap phai nho hon ngay hien tai! Hay nhap lai.(V? du: 01/01/2000)\n";

        } while (!kiemTraNgayHopLe(ngaylap) || !nhoHonNgayHienTai(ngaylap));
        
        // NHAP: So luong nguoi
        do {
            cout << "Nhap so nguoi tham gia (phai > 0): ";
            if (!(cin >> songuoi) || songuoi <= 0) {
                cout << "So nguoi khong hop le. Hay nhap mot so nguyen duong.\n";
                cin.clear();
                cin.ignore(100, '\n');
            } else {
                cin.ignore(); // Consume the newline
                break;
            }
        } while (true);
    }

    void xuat() const {
        cout << " | Ma HD: " << mahd
             << " | Ma KH: " << makh
             << " | Ma Tour: " << matour
             << " | Ngay lap: " << ngaylap
             << " | So nguoi: " << songuoi
             << " | Tong tien: " << fixed << setprecision(0) << tongtien << " vnd" << endl;
    }

    friend ofstream& operator<<(ofstream& out, const HoaDon& h);
    friend ifstream& operator>>(ifstream& in, HoaDon& h);
};

ofstream& operator<<(ofstream& out, const HoaDon& h) {
    out << h.mahd << "," 
        << h.makh << "," 
        << h.matour << "," 
        << h.ngaylap << ","
        << h.songuoi << "," 
        << h.tongtien << "\n";
    return out;
}

ifstream& operator>>(ifstream& in, HoaDon& h) {
    string line;
    if (!getline(in, line)) return in;
    if (line.size() == 0) return in;

    stringstream ss(line);
    string songuoi_s, tongtien_s;
    getline(ss, h.mahd, ',');
    getline(ss, h.makh, ',');
    getline(ss, h.matour, ',');
    getline(ss, h.ngaylap, ',');
    getline(ss, songuoi_s, ','); 
    getline(ss, tongtien_s);

    h.songuoi = atoi(songuoi_s.c_str());
    h.tongtien = atof(tongtien_s.c_str());
    return in;
}

// ==================== H?M TIEN ?CH CHUNG ====================

double timGiaTour(const vector<Tour>& dsTour, const string& matour) {
    for (size_t i = 0; i < dsTour.size(); ++i) {
        if (dsTour[i].getmatour() == matour) {
            return dsTour[i].getgia();
        }
    }
    return -1.0; // Tra ve -1.0 neu ko tim thay gia tour
}
bool kiemTraTrungMaKH(const std::vector<KhachHang>& ds, const std::string& maCanCheck) {
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].getmakh() == maCanCheck) {
            return true; // M? d? tontai
        }
    }
    return false; // M? chua ton tai
}
bool kiemTraTrungMaNV(const std::vector<NhanVien>& ds, const std::string& maCanCheck) {
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].getmanv() == maCanCheck) {
            return true; // M? d? tontai
        }
    }
    return false; // M? chua ton tai
}
bool kiemTraTrungMaTour(const std::vector<Tour>& ds, const std::string& maCanCheck) {
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].getmatour() == maCanCheck) {
            return true; // M? d? tontai
        }
    }
    return false; // M? chua ton tai
}
bool kiemTraTrungMaHD(const std::vector<HoaDon>& ds, const std::string& maCanCheck) {
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].getmahd() == maCanCheck) {
            return true; // M? d? tontai
        }
    }
    return false; // M? chua ton tai
}
// Kh?ch h?ng 
void luuKhachHangFile(const vector<KhachHang>& ds, const string &filename) {
    ofstream f(filename.c_str());
    if (!f) { cout << "Khong mo duoc file de ghi: " << filename << endl; return; }
    for (size_t i = 0; i < ds.size(); ++i) f << ds[i];
    f.close();
    cout << "Da luu " << ds.size() << " khach hang ra file " << filename << endl;
}

void docKhachHangFile(vector<KhachHang>& ds, const string &filename) {
    ifstream f(filename.c_str());
    if (!f) { cout << "Khong mo duoc file: " << filename << endl; return; }
    ds.clear();
    KhachHang k;
    while (f >> k) {
        if (k.gethoten().empty()) continue;
        ds.push_back(k);
    }
    f.close();
    cout << "Da doc file " << filename << ". So khach hang: " << ds.size() << endl;
}

// Nh?n vi?n 
void luuNhanVienFile(const vector<NhanVien>& ds, const string &filename) {
    ofstream f(filename.c_str());
    if (!f) { cout << "Khong mo duoc file de ghi: " << filename << endl; return; }
    for (size_t i = 0; i < ds.size(); ++i) f << ds[i];
    f.close();
    cout << "Da luu " << ds.size() << " nhan vien ra file " << filename << endl;
}

void docNhanVienFile(vector<NhanVien>& ds, const string &filename) {
    ifstream f(filename.c_str());
    if (!f) { cout << "Khong mo duoc file: " << filename << endl; return; }
    ds.clear();
    NhanVien n;
    while (f >> n) {
        if (n.gethoten().empty()) continue;
        ds.push_back(n);
    }
    f.close();
    cout << "Da doc file " << filename << ". So nhan vien: " << ds.size() << endl;
}

// Tour 
void luuTourFile(const vector<Tour>& ds, const string &filename) {
    ofstream f(filename.c_str());
    if (!f) { cout << "Khong mo duoc file de ghi: " << filename << endl; return; }
    for (size_t i = 0; i < ds.size(); ++i) f << ds[i];
    f.close();
    cout << "Da luu " << ds.size() << " tour ra file " << filename << endl;
}

void docTourFile(vector<Tour>& ds, const string &filename) {
    ifstream f(filename.c_str());
    if (!f) { cout << "Khong mo duoc file: " << filename << endl; return; }
    ds.clear();
    Tour t;
    while (f >> t) {
        if (t.getmatour().empty()) continue;
        ds.push_back(t);
    }
    f.close();
    cout << "Da doc file " << filename << ". So tour: " << ds.size() << endl;
}

// H?a don 
void luuHoaDonFile(const vector<HoaDon>& ds, const string &filename) {
    ofstream f(filename.c_str());
    if (!f) { cout << "Khong mo duoc file de ghi: " << filename << endl; return; }
    for (size_t i = 0; i < ds.size(); ++i) f << ds[i];
    f.close();
    cout << "Da luu " << ds.size() << " hoa don ra file " << filename << endl;
}

void docHoaDonFile(vector<HoaDon>& ds, const string &filename) {
    ifstream f(filename.c_str());
    if (!f) { cout << "Khong mo duoc file: " << filename << endl; return; }
    ds.clear();
    HoaDon h;
    while (f >> h) {
        if (h.getmahd().empty()) continue;
        ds.push_back(h);
    }
    f.close();
    cout << "Da doc file " << filename << ". So hoa don: " << ds.size() << endl;
}

// ==================== C?C CHUC NANG QUAN L? ====================
// Kh?ch h?ng 
void themKhachHang(std::vector<KhachHang>& ds) {
    int soluong;
    std::cout << "Ban muon them bao nhieu khach hang? : ";
    std::cin >> soluong;
    std::cin.ignore(); 

    for (int i = 0; i < soluong; ++i) {
        KhachHang k;
        std::string maNhap;
        bool trungMa = false;
        do {
            std::cout << "\n--- Nhap thong tin khach hang thu " << i + 1 << " ---" << std::endl;

            std::cout << "Nhap Ma Khach Hang: ";
            std::getline(std::cin, maNhap);
            
            if (kiemTraTrungMaKH(ds, maNhap)) {
                std::cout << "?? LOI: Ma Khach Hang '" << maNhap << "' da bi trung. Vui long nhap lai!" << std::endl;
                trungMa = true;
            } else {
                trungMa = false;
                k.setmakh(maNhap); 
            }
        } while (trungMa); 
        k.nhap(); 
        
        ds.push_back(k);
        std::cout << "Khach hang thu " << i + 1 << " da them thanh cong." << std::endl;
    }
    
    std::cout << "Da them " << soluong << " khach hang vao danh sach." << std::endl;
}


void lietKeKhachHang(const vector<KhachHang>& ds) {
    if (ds.empty()) { cout << "Danh sach khach hang rong.\n"; return; }
    for (size_t i = 0; i < ds.size(); ++i) {
        cout << "\nKhach hang thu " << i+1 << ":";
        ds[i].xuat();
    }
}

void timKhachHangTheoMa(const vector<KhachHang>& ds) {
    cout << "Nhap ma khach hang can tim: ";
    string ma; getline(cin, ma);
    bool found = false;
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].getmakh() == ma) {
            ds[i].xuat(); found = true; break;
        }
    }
    if (!found) cout << "Khong tim thay ma khach hang.\n";
}

void suaKhachHang(vector<KhachHang>& ds) {
    cout << "Nhap ma khach hang can sua: ";
    string ma; getline(cin, ma);
    int idx = -1;
    for (size_t i = 0; i < ds.size(); ++i) if (ds[i].getmakh() == ma) { idx = i; break; }
    if (idx == -1) { cout << "Khong tim thay.\n"; return; }
    
    // T?o b?n sao t?m, gi? nguy?n m?
    KhachHang temp = ds[idx];
    cout << "Nhap thong tin moi (giu nguyen ma KH):\n";
    temp.nhap();  // Nh?p th?ng tin nhung KH?NG bao g?m m?
    ds[idx] = temp;
    cout << "Da sua.\n";
}

void xoaKhachHang(vector<KhachHang>& ds) {
    cout << "Nhap ma khach hang can xoa: ";
    string ma; getline(cin, ma);
    int idx = -1;
    for (size_t i = 0; i < ds.size(); ++i) if (ds[i].getmakh() == ma) { idx = i; break; }
    if (idx == -1) { cout << "Khong tim thay.\n"; return; }
    ds.erase(ds.begin() + idx);
    cout << "Da xoa khach hang.\n";
}

// Nh?n vi?n 
void themNhanVien(vector<NhanVien>& ds) {
    int soluong;
    cout << "So luong nhan vien muon them: ";
    cin >> soluong;
    cin.ignore();

    for (int i = 0; i < soluong; ++i) {
        NhanVien k;
        std::string maNhap;
        bool trungMa = false;
        do {
            std::cout << "\n--- Nhap thong tin nhan vien thu " << i + 1 << " ---" << std::endl;

            std::cout << "Nhap Ma Nhan vien: ";
            std::getline(std::cin, maNhap);
            
            if (kiemTraTrungMaNV(ds, maNhap)) {
                std::cout << "?? LOI: Ma nhan vien '" << maNhap << "' da bi trung. Vui long nhap lai!" << std::endl;
                trungMa = true;
            } else {
                trungMa = false;
                k.setmanv(maNhap); 
            }
        } while (trungMa); 
        k.nhap(); 
        
        ds.push_back(k);
        std::cout << "Khach hang thu " << i + 1 << " da them thanh cong." << std::endl;
    }

    cout << "\n==> Da them " << soluong << " nhan vien vao danh sach.\n";
}


void lietKeNhanVien(const vector<NhanVien>& ds) {
    if (ds.empty()) { cout << "Danh sach nhan vien rong.\n"; return; }
    for (size_t i = 0; i < ds.size(); ++i) {
        cout << "\nNhan vien thu " << i+1 << ":";
        ds[i].xuat();
    }
}

void timNhanVienTheoMa(const vector<NhanVien>& ds) {
    cout << "Nhap ma nhan vien can tim: ";
    string ma; getline(cin, ma);
    bool found = false;
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].getmanv() == ma) {
            ds[i].xuat(); found = true; break;
        }
    }
    if (!found) cout << "Khong tim thay ma nhan vien.\n";
}
void suaNhanVien(vector<NhanVien>& ds) {
    cout << "Nhap ma nhan vien can sua: ";
    string ma; getline(cin, ma);
    int idx = -1;
    for (size_t i = 0; i < ds.size(); ++i) if (ds[i].getmanv() == ma) { idx = i; break; }
    if (idx == -1) { cout << "Khong tim thay.\n"; return; }
    
    // T?o b?n sao t?m, gi? nguy?n m?
    NhanVien temp = ds[idx];
    cout << "Nhap thong tin moi (giu nguyen ma NV):\n";
    temp.nhap();  // Nh?p th?ng tin nhung KH?NG bao g?m m?
    ds[idx] = temp;
    cout << "Da sua nhan vien.\n";
}

void xoaNhanVien(vector<NhanVien>& ds) {
    cout << "Nhap ma nhan vien can xoa: ";
    string ma; getline(cin, ma);
    int idx = -1;
    for (size_t i = 0; i < ds.size(); ++i) if (ds[i].getmanv() == ma) { idx = i; break; }
    if (idx == -1) { cout << "Khong tim thay.\n"; return; }
    ds.erase(ds.begin() + idx);
    cout << "Da xoa nhan vien.\n";
}

// Tour 
void themTour(vector<Tour>& ds) {
    int soluong;
    cout << "Ban muon them bao nhieu tour? ";
    cin >> soluong;
    cin.ignore();

    for (int i = 0; i < soluong; ++i) {
        Tour k;
        std::string maNhap;
        bool trungMa = false;
        do {
            std::cout << "\n--- Nhap thong tin tour thu " << i + 1 << " ---" << std::endl;

            std::cout << "Nhap Ma tour: ";
            std::getline(std::cin, maNhap);
            
            if (kiemTraTrungMaTour(ds, maNhap)) {
                std::cout << "?? LOI: Ma Tour '" << maNhap << "' da bi trung. Vui long nhap lai!" << std::endl;
                trungMa = true;
            } else {
                trungMa = false;
                k.setmatour(maNhap); 
            }
        } while (trungMa); 
        
        k.nhap(); 
        
        ds.push_back(k);
        std::cout << "Thong tin tour thu " << i + 1 << " da them thanh cong." << std::endl;
    }

    cout << "\n==> Da them " << soluong << " tour vao danh sach.\n";
}

void lietKeTour(const vector<Tour>& ds) {
    if (ds.empty()) { cout << "Danh sach tour rong.\n"; return; }
    for (size_t i = 0; i < ds.size(); ++i) {
        cout << "\nTour thu " << i+1 << ":";
        ds[i].xuat();
    }
}

void timTourTheoMa(const vector<Tour>& ds) {
    cout << "Nhap ma tour can tim: ";
    string ma; getline(cin, ma);
    bool found = false;
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].getmatour() == ma) {
            ds[i].xuat(); found = true; break;
        }
    }
    if (!found) cout << "Khong tim thay ma tour.\n";
}
void suaTour(vector<Tour>& ds) {
    cout << "Nhap ma tour can sua: ";
    string ma; getline(cin, ma);
    int idx = -1;
    for (size_t i = 0; i < ds.size(); ++i) if (ds[i].getmatour() == ma) { idx = i; break; }
    if (idx == -1) { cout << "Khong tim thay.\n"; return; }
    
    // T?o b?n sao t?m, gi? nguy?n m?
    Tour temp = ds[idx];
    cout << "Nhap thong tin moi (giu nguyen ma tour):\n";
    temp.nhap();  // Nh?p th?ng tin nhung KH?NG bao g?m m?
    ds[idx] = temp;
    cout << "Da sua tour.\n";
}

void xoaTour(vector<Tour>& ds) {
    cout << "Nhap ma tour can xoa: ";
    string ma; getline(cin, ma);
    int idx = -1;
    for (size_t i = 0; i < ds.size(); ++i) if (ds[i].getmatour() == ma) { idx = i; break; }
    if (idx == -1) { cout << "Khong tim thay.\n"; return; }
    ds.erase(ds.begin() + idx);
    cout << "Da xoa tour.\n";
}

// H?a don 
void themHoaDon(vector<HoaDon>& dsHD, const vector<Tour>& dsTour) { 
    int soluong;
    cout << "Ban muon tao bao nhieu hoa don? ";
    cin >> soluong;
    cin.ignore();
    
        for (int i = 0; i < soluong; ++i) {
        HoaDon h; 
        std::string maNhap;
        bool trungMa = false;
        
        // 1. Nh?p v? ki?m tra tr?ng M? H?a ?on (mahd)
        do {
            std::cout << "\n--- Nhap thong tin hoa don thu " << i + 1 << " ---" << std::endl;
            std::cout << "Nhap Ma hoa don: ";
            std::getline(std::cin, maNhap);
            
            if (kiemTraTrungMaHD(dsHD, maNhap)) {
                std::cout << "?? LOI: Ma hoa don '" << maNhap << "' da bi trung. Vui long nhap lai!" << std::endl;
                trungMa = true;
            } else {
                trungMa = false;
                h.setmahd(maNhap); 
            }
        } while (trungMa); 
        
        h.nhap(); 
        
        double gia = timGiaTour(dsTour, h.getmatour());
        
        if (gia >= 0) {
            double tongtien = h.getsonguoi() * gia;
            h.setTongTien(tongtien);
            dsHD.push_back(h);
            cout << "==> Tao hoa don thu " << i + 1 << " thanh cong. Tong tien: " 
                 << fixed << setprecision(0) << tongtien << " vnd\n";
        } else {
            cout << "==> LOI: Khong tim thay ma tour '" << h.getmatour() << "' cho HD '" << h.getmahd() << "'. Khong the tinh tong tien. Hoa don khong duoc them.\n";
        }
    }

    cout << "\n==> Da tao " << soluong << " hoa don vao danh sach (neu hop le).\n";
}

void lietKeHoaDon(const vector<HoaDon>& ds) {
    if (ds.empty()) { cout << "Danh sach hoa don rong.\n"; return; }
    for (size_t i = 0; i < ds.size(); ++i) {
        cout << "\nHoa don thu " << i+1 << ":";
        ds[i].xuat();
    }
}

void timHoaDonTheoMa(const vector<HoaDon>& ds) {
    cout << "Nhap ma hoa don can tim: ";
    string ma; getline(cin, ma);
    bool found = false;
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].getmahd() == ma) {
            ds[i].xuat(); found = true; break;
        }
    }
    if (!found) cout << "Khong tim thay ma hoa don.\n";
}
void suaHoaDon(vector<HoaDon>& dsHD, const vector<Tour>& dsTour) {
    cout << "Nhap ma hoa don can sua: ";
    string ma; getline(cin, ma);
    int idx = -1;
    for (size_t i = 0; i < dsHD.size(); ++i) if (dsHD[i].getmahd() == ma) { idx = i; break; }
    if (idx == -1) { cout << "Khong tim thay.\n"; return; }
    
    // Gi? nguy?n m? h?a don, ch? nh?p th?ng tin kh?c
    HoaDon h_temp;
    h_temp.setmahd(ma);  // GI? NGUY?N M? CU
    cout << "Nhap thong tin moi (giu nguyen ma HD):\n";
    h_temp.nhap();  // Nh?p th?ng tin nhung KH?NG bao g?m m?
    
    double gia = timGiaTour(dsTour, h_temp.getmatour());
    if (gia >= 0) {
        double tongtien = h_temp.getsonguoi() * gia;
        h_temp.setTongTien(tongtien);
        dsHD[idx] = h_temp;
        cout << "Da sua hoa don. Tong tien moi: " << fixed << setprecision(0) << tongtien << " vnd\n";
    } else {
        cout << "==> LOI: Khong tim thay ma tour moi '" << h_temp.getmatour() << "'. Khong the sua hoa don.\n";
    }
}

void xoaHoaDon(vector<HoaDon>& ds) {
    cout << "Nhap ma hoa don can xoa: ";
    string ma; getline(cin, ma);
    int idx = -1;
    for (size_t i = 0; i < ds.size(); ++i) if (ds[i].getmahd() == ma) { idx = i; break; }
    if (idx == -1) { cout << "Khong tim thay.\n"; return; }
    ds.erase(ds.begin() + idx);
    cout << "Da xoa hoa don.\n";
}

// Thong ke doanh thu 
void thongKeDoanhThu(const vector<HoaDon>& ds) {
    double tong = 0;
    int tongdon=0;
    for (size_t i = 0; i < ds.size(); ++i) 
	    {tong += ds[i].gettongtien();
	    tongdon++;}
    cout << "Tong doanh thu: " << fixed << setprecision(0) << tong << " vnd\n" 
	     << "Tong don hang: "<< tongdon << endl;
}

// ==================== MENU CON ====================
void menuQuanLyKhachHang(vector<KhachHang>& dsKH) {
    int ch;
    do {
        cout << "\n--- QUAN LY KHACH HANG ---\n";
        cout << "1. Them khach hang\n2. Liet ke danh sach khach hang\n3. Tim kiem khach hang theo Ma KH\n4. Sua thong tin khach hang\n5. Xoa khach hang\n6. Luu file\n7. Doc file\n0. Quay lai\nChon: ";
        cin >> ch; cin.ignore();
        if (ch == 1) themKhachHang(dsKH);
        else if (ch == 2) lietKeKhachHang(dsKH);
        else if (ch == 3) timKhachHangTheoMa(dsKH);
        else if (ch == 4) suaKhachHang(dsKH);
        else if (ch == 5) xoaKhachHang(dsKH);
        else if (ch == 6) luuKhachHangFile(dsKH, "khachhang.txt");
        else if (ch == 7) docKhachHangFile(dsKH, "khachhang.txt");
        else if (ch == 0) break;
        else cout << "Lua chon khong hop le.\n";
    } while (true);
}

void menuQuanLyNhanVien(vector<NhanVien>& dsNV) {
    int ch;
    do {
        cout << "\n--- QUAN LY NHAN VIEN ---\n";
        cout << "1. Them nhan vien\n2. Liet ke danh sach nhan vien\n3. Tim kiem nhan vien theo ma nhan vien\n4. Sua thong tin nhan vien\n5. Xoa nhan vien\n6. Luu file\n7. Doc file\n0. Quay lai\nChon: ";
        cin >> ch; cin.ignore();
        if (ch == 1) themNhanVien(dsNV);
        else if (ch == 2) lietKeNhanVien(dsNV);
        else if (ch == 3) timNhanVienTheoMa(dsNV);
        else if (ch == 4) suaNhanVien(dsNV);
        else if (ch == 5) xoaNhanVien(dsNV);
        else if (ch == 6) luuNhanVienFile(dsNV, "nhanvien.txt");
        else if (ch == 7) docNhanVienFile(dsNV, "nhanvien.txt");
        else if (ch == 0) break;
        else cout << "Lua chon khong hop le.\n";
    } while (true);
}

void menuQuanLyTour(vector<Tour>& dsTour) {
    int ch;
    do {
        cout << "\n--- QUAN LY TOUR ---\n";
        cout << "1. Them tour\n2. Liet ke danh sach tour\n3. Tim kiem tour theo ma tour \n4. Sua thong tin tour\n5. Xoa tour\n6. Luu file\n7. Doc file\n0. Quay lai\nChon: ";
        cin >> ch; cin.ignore();
        if (ch == 1) themTour(dsTour);
        else if (ch == 2) lietKeTour(dsTour);
        else if (ch == 3) timTourTheoMa(dsTour);
        else if (ch == 4) suaTour(dsTour);
        else if (ch == 5) xoaTour(dsTour);
        else if (ch == 6) luuTourFile(dsTour, "tour.txt");
        else if (ch == 7) docTourFile(dsTour, "tour.txt");
        else if (ch == 0) break;
        else cout << "Lua chon khong hop le.\n";
    } while (true);
}

void menuQuanLyHoaDon(vector<HoaDon>& dsHD, const vector<Tour>& dsTour) { // Th?m dsTour

    int ch;
    do {
        cout << "\n--- QUAN LY HOA DON ---\n";
        cout << "1. Tao hoa don\n2. Liet ke danh sach hoa don\n3. Tim kiem hoa don theo ma hoa don \n4. Sua thong tin hoa don\n5. Xoa hoa don\n6. Luu file\n7. Doc file\n8. Thong ke doanh thu\n0. Quay lai\nChon: ";
        cin >> ch; cin.ignore();
        if (ch == 1) themHoaDon(dsHD, dsTour); // Truy?n dsTour d? t?nh t?ng ti?n
        else if (ch == 2) lietKeHoaDon(dsHD);
        else if (ch == 3) timHoaDonTheoMa(dsHD);
        else if (ch == 4) suaHoaDon(dsHD, dsTour); // Truy?n dsTour d? t?nh l?i t?ng ti?n
        else if (ch == 5) xoaHoaDon(dsHD);
        else if (ch == 6) luuHoaDonFile(dsHD, "hoadon.txt");
        else if (ch == 7) docHoaDonFile(dsHD, "hoadon.txt");
        else if (ch == 8) thongKeDoanhThu(dsHD);
        else if (ch == 0) break;
        else cout << "Lua chon khong hop le.\n";
    } while (true);
}

// ==================== MAIN ====================
int main() {
    // Tang d? ch?nh x?c (setprecision) cho vi?c hi?n th? ti?n t? trong h?m xu?t
    cout << fixed;

    vector<KhachHang> dsKH;
    vector<NhanVien> dsNV;
    vector<Tour> dsTour;
    vector<HoaDon> dsHD;

    // T?i d? li?u l?c kh?i d?ng
    docKhachHangFile(dsKH, "khachhang.txt");
    docNhanVienFile(dsNV, "nhanvien.txt");
    docTourFile(dsTour, "tour.txt");
    docHoaDonFile(dsHD, "hoadon.txt");

    int chon;
    do {
        cout << "\n========== MENU CHINH ==========\n";
        cout << "1. Quan ly khach hang\n";
        cout << "2. Quan ly nhan vien\n";
        cout << "3. Quan ly tour\n";
        cout << "4. Quan ly hoa don\n";
        cout << "0. Thoat\n";
        cout << "================================\n";
        cout << "Nhap lua chon: ";
        
        if (!(cin >> chon)) {
            // Xu l? loi nhap (v? du: nguoi d?ng nhap chu thay v? so)
            cin.clear();
            cin.ignore(100, '\n');
            chon = -1; // Dat gia tri khong hop le
        } else {
            cin.ignore();
        }
        
        if (chon == 1) menuQuanLyKhachHang(dsKH);
        else if (chon == 2) menuQuanLyNhanVien(dsNV);
        else if (chon == 3) menuQuanLyTour(dsTour);
        else if (chon == 4) menuQuanLyHoaDon(dsHD, dsTour); 
        else if (chon == 0) {
            cout << "Muon luu tat ca du lieu ra file truoc khi thoat? (y/n): ";
            string tt; getline(cin, tt);
            if (!tt.empty() && (tt[0]=='y' || tt[0]=='Y')) {
                luuKhachHangFile(dsKH, "khachhang.txt");
                luuNhanVienFile(dsNV, "nhanvien.txt");
                luuTourFile(dsTour, "tour.txt");
                luuHoaDonFile(dsHD, "hoadon.txt");
            }
            cout << "Thoat chuong trinh. Cam on!\n";
            break;
        } else if (chon != -1) {
            cout << "Lua chon khong hop le.\n";
        }

    } while (true);

    return 0;
}

