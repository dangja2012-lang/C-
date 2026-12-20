#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

const int MAX_CAU_HOI = 100;
const int MAX_NGUOI_CHOI = 200;
const string FILE_CAU_HOI = "cauhoi.txt";
const string FILE_XEP_HANG = "bangxephang.txt";

struct CauHoi {
    string noiDung;
    string dapAn[4];
    char dapAnDung;
};

struct NguoiChoi {
    string ten;
    double diem;
};

// Loai bo khoang trang thua va ky tu '\r' o dau va cuoi chuoi
string lamSachChuoi(string s) {
    while (!s.empty() && (s[0] == ' ' || s[0] == '\t' || s[0] == '\r')) {
        s.erase(0, 1);
    }
    while (!s.empty() && (s[s.length() - 1] == ' ' || s[s.length() - 1] == '\t' || s[s.length() - 1] == '\r')) {
        s.erase(s.length() - 1, 1);
    }
    return s;
}

// Chuyen mot ky tu chu thuong sang chu hoa
char sangChuHoa(char c) {
    if (c >= 'a' && c <= 'z') {
        return c - ('a' - 'A');
    }
    return c;
}

// Doc toan bo cau hoi tu file cauhoi.txt vao mang
bool docCauHoi(const string& tenFile, CauHoi ds[], int& soLuong) {
    ifstream file(tenFile.c_str());
    soLuong = 0;

    if (!file.is_open()) {
        cout << "Loi: Khong tim thay file \"" << tenFile << "\"!\n";
        cout << "Vui long kiem tra lai file hoac chon chuc nang Them cau hoi.\n\n";
        return false;
    }

    string dong;
    while (soLuong < MAX_CAU_HOI && getline(file, dong)) {
        dong = lamSachChuoi(dong);
        if (dong.empty()) {
            continue; // Bo qua dong trong giua cac cau hoi (neu co)
        }

        CauHoi ch;
        ch.noiDung = dong;

        bool docDu = true;
        for (int i = 0; i < 4; i++) {
            if (!getline(file, ch.dapAn[i])) {
                docDu = false;
                break;
            }
            ch.dapAn[i] = lamSachChuoi(ch.dapAn[i]);
        }

        string dongDapAnDung;
        if (!docDu || !getline(file, dongDapAnDung)) {
            break;
        }
        dongDapAnDung = lamSachChuoi(dongDapAnDung);
        if (dongDapAnDung.empty()) {
            break;
        }

        ch.dapAnDung = sangChuHoa(dongDapAnDung[0]);
        ds[soLuong] = ch;
        soLuong++;
    }

    file.close();
    return true;
}

// Nhap va kiem tra dap an hop le (A, B, C, D - khong phan biet hoa thuong)
char nhapDapAnHopLe(const string& loiNhac) {
    string nhap;
    while (true) {
        cout << loiNhac;
        getline(cin, nhap);
        nhap = lamSachChuoi(nhap);

        if (nhap.length() == 1) {
            char c = sangChuHoa(nhap[0]);
            if (c == 'A' || c == 'B' || c == 'C' || c == 'D') {
                return c;
            }
        }
        cout << "Dap an khong hop le! Chi duoc nhap A, B, C hoac D. Vui long nhap lai.\n";
    }
}

// Xep loai hoc luc dua tren diem thang 10
string xepLoaiDiem(double diem) {
    if (diem >= 8.0) {
        return "Gioi";
    } else if (diem >= 6.5) {
        return "Kha";
    } else if (diem >= 5.0) {
        return "Trung binh";
    } else {
        return "Yeu";
    }
}

// Ghi noi ten va diem cua nguoi choi vao cuoi file bangxephang.txt
void luuKetQua(const string& tenFile, const NguoiChoi& nc) {
    ofstream file(tenFile.c_str(), ios::app);
    if (!file.is_open()) {
        cout << "Loi: Khong the mo file \"" << tenFile << "\" de luu ket qua!\n";
        return;
    }

    file << nc.ten << "," << fixed << setprecision(1) << nc.diem << "\n";
    file.close();
}

// Chay mot luot choi quiz, cham diem va luu ket qua vao bang xep hang
void choiQuiz(CauHoi ds[], int soLuong) {
    if (soLuong == 0) {
        cout << "\nChua co cau hoi nao de choi! Hay kiem tra file cauhoi.txt hoac them cau hoi moi.\n";
        return;
    }

    string tenNguoiChoi;
    do {
        cout << "\nNhap ten: ";
        getline(cin, tenNguoiChoi);
        tenNguoiChoi = lamSachChuoi(tenNguoiChoi);
        if (tenNguoiChoi.empty()) {
            cout << "Ten khong duoc de trong! Vui long nhap lai.\n";
        } else if (tenNguoiChoi.find(',') != string::npos) {
            cout << "Ten khong duoc chua dau phay (','). Vui long nhap lai.\n";
            tenNguoiChoi = "";
        }
    } while (tenNguoiChoi.empty());

    int soCauDung = 0;

    for (int i = 0; i < soLuong; i++) {
        cout << "\nCau " << (i + 1) << "/" << soLuong << ": " << ds[i].noiDung << "\n";
        for (int j = 0; j < 4; j++) {
            cout << ds[i].dapAn[j] << "\n";
        }

        char traLoi = nhapDapAnHopLe("Dap an cua ban: ");
        if (traLoi == ds[i].dapAnDung) {
            cout << "Chinh xac!\n";
            soCauDung++;
        } else {
            cout << "Sai roi! Dap an dung la " << ds[i].dapAnDung << ".\n";
        }
    }

    int soCauSai = soLuong - soCauDung;
    double diem = (double)soCauDung / soLuong * 10.0;
    string xepLoai = xepLoaiDiem(diem);

    cout << "\n--- KET QUA ---\n";
    cout << "Nguoi choi: " << tenNguoiChoi << "\n";
    cout << "So cau dung: " << soCauDung << "/" << soLuong << "\n";
    cout << "So cau sai:  " << soCauSai << "/" << soLuong << "\n";
    cout << "Diem: " << fixed << setprecision(1) << diem << "\n";
    cout << "Xep loai: " << xepLoai << "\n";

    NguoiChoi nc;
    nc.ten = tenNguoiChoi;
    nc.diem = diem;
    luuKetQua(FILE_XEP_HANG, nc);
}

// Sap xep danh sach nguoi choi theo diem giam dan bang thuat toan Bubble Sort
void sapXepBangXepHang(NguoiChoi ds[], int soLuong) {
    for (int i = 0; i < soLuong - 1; i++) {
        for (int j = 0; j < soLuong - i - 1; j++) {
            if (ds[j].diem < ds[j + 1].diem) {
                NguoiChoi tam = ds[j];
                ds[j] = ds[j + 1];
                ds[j + 1] = tam;
            }
        }
    }
}

// Doc du lieu tu bangxephang.txt, sap xep giam dan va hien thi ra man hinh
void hienBangXepHang(const string& tenFile) {
    ifstream file(tenFile.c_str());
    if (!file.is_open()) {
        cout << "\nChua co du lieu bang xep hang (khong tim thay file \"" << tenFile << "\").\n";
        return;
    }

    NguoiChoi ds[MAX_NGUOI_CHOI];
    int soLuong = 0;
    string dong;

    while (soLuong < MAX_NGUOI_CHOI && getline(file, dong)) {
        dong = lamSachChuoi(dong);
        if (dong.empty()) {
            continue;
        }

        size_t viTriPhay = dong.rfind(',');
        if (viTriPhay == string::npos) {
            continue;
        }

        string ten = lamSachChuoi(dong.substr(0, viTriPhay));
        string chuoiDiem = lamSachChuoi(dong.substr(viTriPhay + 1));

        try {
            double diem = stod(chuoiDiem);
            ds[soLuong].ten = ten;
            ds[soLuong].diem = diem;
            soLuong++;
        } catch (...) {
            continue; // Bo qua dong bi loi dinh dang diem
        }
    }
    file.close();

    if (soLuong == 0) {
        cout << "\nBang xep hang hien dang trong.\n";
        return;
    }

    sapXepBangXepHang(ds, soLuong);

    cout << "\n===== BANG XEP HANG =====\n";
    for (int i = 0; i < soLuong; i++) {
        cout << (i + 1) << ". " << left << setw(20) << ds[i].ten
             << " - " << fixed << setprecision(1) << ds[i].diem << "\n";
    }
}

// Nhap mot cau hoi moi tu ban phim, ghi noi vao file cauhoi.txt va cap nhat bo nho
void themCauHoi(const string& tenFile, CauHoi ds[], int& soLuong) {
    if (soLuong >= MAX_CAU_HOI) {
        cout << "\nBo nho cau hoi da day (toi da " << MAX_CAU_HOI << " cau)!\n";
        return;
    }

    CauHoi moi;
    cout << "\n--- THEM CAU HOI MOI ---\n";

    do {
        cout << "Nhap noi dung cau hoi: ";
        getline(cin, moi.noiDung);
        moi.noiDung = lamSachChuoi(moi.noiDung);
        if (moi.noiDung.empty()) {
            cout << "Noi dung cau hoi khong duoc de trong!\n";
        }
    } while (moi.noiDung.empty());

    char nhan[4] = {'A', 'B', 'C', 'D'};
    for (int i = 0; i < 4; i++) {
        string noiDungDapAn;
        do {
            cout << "Nhap dap an " << nhan[i] << ": ";
            getline(cin, noiDungDapAn);
            noiDungDapAn = lamSachChuoi(noiDungDapAn);
            if (noiDungDapAn.empty()) {
                cout << "Dap an khong duoc de trong!\n";
            }
        } while (noiDungDapAn.empty());

        // Tu dong them tien to "A. ", "B. ", ... neu nguoi dung chua nhap
        string tienTo = string(1, nhan[i]) + ".";
        if (noiDungDapAn.length() >= 2 && sangChuHoa(noiDungDapAn[0]) == nhan[i] && noiDungDapAn[1] == '.') {
            moi.dapAn[i] = noiDungDapAn;
        } else {
            moi.dapAn[i] = tienTo + " " + noiDungDapAn;
        }
    }

    moi.dapAnDung = nhapDapAnHopLe("Nhap dap an dung (A/B/C/D): ");

    ofstream file(tenFile.c_str(), ios::app);
    if (!file.is_open()) {
        cout << "Loi: Khong the mo file \"" << tenFile << "\" de ghi cau hoi!\n";
        return;
    }

    file << moi.noiDung << "\n";
    for (int i = 0; i < 4; i++) {
        file << moi.dapAn[i] << "\n";
    }
    file << moi.dapAnDung << "\n";
    file.close();

    ds[soLuong] = moi;
    soLuong++;

    cout << "Da them cau hoi thanh cong! Tong so cau hoi hien tai: " << soLuong << ".\n";
}

// Hien thi menu chinh va tra ve lua chon hop le cua nguoi dung
int hienMenuVaChon() {
    int luaChon;
    while (true) {
        cout << "\n===== QUIZ VUI =====\n";
        cout << "1. Choi quiz\n";
        cout << "2. Xem bang xep hang\n";
        cout << "3. Them cau hoi\n";
        cout << "0. Thoat\n";
        cout << "Ban chon: ";

        if (cin >> luaChon) {
            cin.ignore(10000, '\n');
            if (luaChon >= 0 && luaChon <= 3) {
                return luaChon;
            }
            cout << "Lua chon khong hop le! Vui long chon tu 0 den 3.\n";
        } else {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Vui long nhap mot so tu 0 den 3!\n";
        }
    }
}

int main() {
    CauHoi dsCauHoi[MAX_CAU_HOI];
    int soLuongCauHoi = 0;

    if (docCauHoi(FILE_CAU_HOI, dsCauHoi, soLuongCauHoi)) {
        cout << "Da tai thanh cong " << soLuongCauHoi << " cau hoi tu file " << FILE_CAU_HOI << ".\n";
    }

    int luaChon;
    do {
        luaChon = hienMenuVaChon();

        switch (luaChon) {
            case 1:
                choiQuiz(dsCauHoi, soLuongCauHoi);
                break;
            case 2:
                hienBangXepHang(FILE_XEP_HANG);
                break;
            case 3:
                themCauHoi(FILE_CAU_HOI, dsCauHoi, soLuongCauHoi);
                break;
            case 0:
                cout << "Tam biet! Hen gap lai.\n";
                break;
        }
    } while (luaChon != 0);

    return 0;
}
