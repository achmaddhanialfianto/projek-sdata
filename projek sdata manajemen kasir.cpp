/* solaria_erp_v3.cpp
   ERP Solaria v3 - Full single-file
   Fitur: login multi-role, karyawan, menu, bahan, transaksi, struk,
          loyalty/member, diskon, laporan, export CSV, persist file,
          linked list, doubly linked list, array statis, array dinamis, rekursi.
   Penulis: (versi gabungan untuk tugas mahasiswa)
   Kompatibilitas: Dev-C++ / Code::Blocks / g++
*/

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <algorithm>

using namespace std;

/* ============================
   Helper utilities
   ============================ */
static inline std::string trim(const std::string &s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}
int strToInt(const string &s) {
    stringstream ss(s);
    int x = 0;
    ss >> x;
    return x;
}
double strToDouble(const string &s) {
    stringstream ss(s);
    double x = 0.0;
    ss >> x;
    return x;
}
string nowDatetimeStr() {
    time_t t = time(NULL);
    tm *lt = localtime(&t);
    char buf[25];
    sprintf(buf, "%04d-%02d-%02d %02d:%02d:%02d",
            lt->tm_year+1900, lt->tm_mon+1, lt->tm_mday,
            lt->tm_hour, lt->tm_min, lt->tm_sec);
    return string(buf);
}
string today_date_str() {
    time_t t = time(NULL);
    tm *lt = localtime(&t);
    char buf[20];
    sprintf(buf, "%04d-%02d-%02d", lt->tm_year+1900, lt->tm_mon+1, lt->tm_mday);
    return string(buf);
}

/* ============================
   Base class Person
   ============================ */
class Person {
protected:
    string nama;
    string alamat;
    string telepon;
public:
    Person(): nama(""), alamat(""), telepon("") {}
    Person(const string &n, const string &a, const string &t): nama(n), alamat(a), telepon(t) {}
    virtual ~Person() {}
    void setNama(const string &n) { nama = n; }
    string getNama() const { return nama; }
    void setAlamat(const string &a) { alamat = a; }
    string getAlamat() const { return alamat; }
    void setTelepon(const string &t) { telepon = t; }
    string getTelepon() const { return telepon; }
    virtual void display() const {
        cout << "Nama: " << nama << ", Alamat: " << alamat << ", Telepon: " << telepon;
    }
};

/* ============================
   Karyawan (Person)
   ============================ */
class Karyawan : public Person {
private:
    int id;
    string posisi;
    double gaji;
public:
    Karyawan(): Person(), id(0), posisi(""), gaji(0.0) {}
    Karyawan(int _id, const string &_nama, const string &_posisi, double _gaji,
             const string &_alamat = "", const string &_telepon = "")
    : Person(_nama, _alamat, _telepon), id(_id), posisi(_posisi), gaji(_gaji) {}

    void setId(int _id) { id = _id; }
    int getId() const { return id; }
    void setPosisi(const string &_p) { posisi = _p; }
    string getPosisi() const { return posisi; }
    void setGaji(double _g) { gaji = _g; }
    double getGaji() const { return gaji; }

    void display() const {
        cout << "ID: " << id << " | Nama: " << nama << " | Posisi: " << posisi << " | Gaji: " << gaji;
    }

    string serialize() const {
        stringstream ss;
        ss << id << "|" << nama << "|" << posisi << "|" << gaji << "|" << alamat << "|" << telepon;
        return ss.str();
    }
    static Karyawan deserialize(const string &line) {
        stringstream ss(line);
        string token;
        vector<string> parts;
        while (getline(ss, token, '|')) parts.push_back(token);
        Karyawan k;
        if (parts.size() >= 6) {
            k.id = strToInt(parts[0]);
            k.nama = parts[1];
            k.posisi = parts[2];
            k.gaji = strToDouble(parts[3]);
            k.alamat = parts[4];
            k.telepon = parts[5];
        }
        return k;
    }
};

/* ============================
   MenuItem (array statis)
   ============================ */
class MenuItem {
private:
    int id;
    string nama;
    double harga;
    bool tersedia;
public:
    MenuItem(): id(0), nama(""), harga(0.0), tersedia(false) {}
    MenuItem(int _id, const string &_nama, double _harga, bool _tersedia = true)
    : id(_id), nama(_nama), harga(_harga), tersedia(_tersedia) {}
    int getId() const { return id; }
    void setId(int v) { id = v; }
    string getNama() const { return nama; }
    void setNama(const string &n) { nama = n; }
    double getHarga() const { return harga; }
    void setHarga(double h) { harga = h; }
    bool isTersedia() const { return tersedia; }
    void setTersedia(bool t) { tersedia = t; }
    void display() const {
        cout << setw(3) << id << " | " << setw(30) << left << nama << right << " | " << setw(8) << harga << " | " << (tersedia ? "Y" : "N") << endl;
    }
    string serialize() const {
        stringstream ss;
        ss << id << "|" << nama << "|" << harga << "|" << (tersedia ? "1" : "0");
        return ss.str();
    }
    static MenuItem deserialize(const string &line) {
        stringstream ss(line);
        string token;
        vector<string> p;
        while (getline(ss, token, '|')) p.push_back(token);
        MenuItem m;
        if (p.size() >= 4) {
            m.id = strToInt(p[0]);
            m.nama = p[1];
            m.harga = strToDouble(p[2]);
            m.tersedia = (p[3] == "1");
        }
        return m;
    }
};

/* ============================
   BahanBaku Singly Linked List
   ============================ */
struct BahanNode {
    string nama;
    int stok;
    string satuan;
    string tanggal;
    BahanNode *next;
    BahanNode(const string &n = "", int s = 0, const string &sat = "", const string &t = "") 
        : nama(n), stok(s), satuan(sat), tanggal(t), next(NULL) {}
};
class BahanList {
private:
    BahanNode *head;
public:
    BahanList(): head(NULL) {}
    ~BahanList() {
        BahanNode *cur = head;
        while (cur) {
            BahanNode *n = cur->next;
            delete cur;
            cur = n;
        }
    }
    void insert(const string &nama, int stok, const string &satuan) {
        BahanNode *n = new BahanNode(nama, stok, satuan, today_date_str());
        n->next = head;
        head = n;
    }
    BahanNode* find(const string &nama) {
        BahanNode *cur = head;
        while (cur) {
            if (cur->nama == nama) return cur;
            cur = cur->next;
        }
        return NULL;
    }
    bool updateStok(const string &nama, int delta) {
        BahanNode *prev = NULL;
        BahanNode *cur = head;
        while (cur) {
            if (cur->nama == nama) {
                cur->stok += delta;
                cur->tanggal = today_date_str();
                if (cur->stok <= 0) {
                    if (prev) prev->next = cur->next;
                    else head = cur->next;
                    delete cur;
                }
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
    bool remove(const string &nama) {
        BahanNode *prev = NULL;
        BahanNode *cur = head;
        while (cur) {
            if (cur->nama == nama) {
                if (prev) prev->next = cur->next;
                else head = cur->next;
                delete cur;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }
    void display() const {
        cout << "=== Daftar Bahan Baku ===" << endl;
        BahanNode *cur = head;
        if (!cur) {
            cout << "Belum ada bahan tercatat." << endl;
            return;
        }
        cout << left << setw(25) << "Nama" << setw(10) << "Stok" << setw(8) << "Satuan" << setw(12) << "Terakhir" << endl;
        while (cur) {
            cout << left << setw(25) << cur->nama << setw(10) << cur->stok << setw(8) << cur->satuan << setw(12) << cur->tanggal << endl;
            cur = cur->next;
        }
    }
    vector<string> serializeAll() const {
        vector<string> lines;
        BahanNode *cur = head;
        while (cur) {
            stringstream ss;
            ss << cur->nama << "|" << cur->stok << "|" << cur->satuan << "|" << cur->tanggal;
            lines.push_back(ss.str());
            cur = cur->next;
        }
        return lines;
    }
    void loadFrom(const vector<string> &lines) {
        // clear
        BahanNode *cur = head;
        while (cur) {
            BahanNode *n = cur->next;
            delete cur;
            cur = n;
        }
        head = NULL;
        for (size_t i = 0; i < lines.size(); ++i) {
            string ln = lines[i];
            string a,b,c,d;
            stringstream ss(ln);
            getline(ss,a,'|'); getline(ss,b,'|'); getline(ss,c,'|'); getline(ss,d,'|');
            int stok = strToInt(b);
            insert(a, stok, c);
            if (head) head->tanggal = d;
        }
    }
};

/* ============================
   TransHistory - Doubly Linked List
   ============================ */
struct TransHistoryNode {
    int transaksiId;
    string ringkasan;
    TransHistoryNode *prev;
    TransHistoryNode *next;
    TransHistoryNode(int id = 0, const string &r = "") : transaksiId(id), ringkasan(r), prev(NULL), next(NULL) {}
};
class TransHistory {
private:
    TransHistoryNode *head;
    TransHistoryNode *tail;
public:
    TransHistory(): head(NULL), tail(NULL) {}
    ~TransHistory() {
        TransHistoryNode *cur = head;
        while (cur) {
            TransHistoryNode *n = cur->next;
            delete cur;
            cur = n;
        }
    }
    void pushBack(int id, const string &r) {
        TransHistoryNode *n = new TransHistoryNode(id, r);
        if (!tail) {
            head = tail = n;
        } else {
            tail->next = n;
            n->prev = tail;
            tail = n;
        }
    }
    void displayForward() const {
        cout << "=== Riwayat Transaksi (Maju) ===" << endl;
        TransHistoryNode *cur = head;
        if (!cur) { cout << "Belum ada riwayat." << endl; return; }
        while (cur) {
            cout << "ID: " << cur->transaksiId << " | " << cur->ringkasan << endl;
            cur = cur->next;
        }
    }
    void displayBackward() const {
        cout << "=== Riwayat Transaksi (Mundur) ===" << endl;
        TransHistoryNode *cur = tail;
        if (!cur) { cout << "Belum ada riwayat." << endl; return; }
        while (cur) {
            cout << "ID: " << cur->transaksiId << " | " << cur->ringkasan << endl;
            cur = cur->prev;
        }
    }
    vector<string> serializeAll() const {
        vector<string> lines;
        TransHistoryNode *cur = head;
        while (cur) {
            stringstream ss;
            ss << cur->transaksiId << "|" << cur->ringkasan;
            lines.push_back(ss.str());
            cur = cur->next;
        }
        return lines;
    }
    void loadFrom(const vector<string> &lines) {
        // clear
        TransHistoryNode *cur = head;
        while (cur) {
            TransHistoryNode *n = cur->next;
            delete cur;
            cur = n;
        }
        head = tail = NULL;
        for (size_t i = 0; i < lines.size(); ++i) {
            string ln = lines[i];
            string a,b;
            stringstream ss(ln);
            getline(ss,a,'|'); getline(ss,b,'|');
            int id = strToInt(a);
            pushBack(id,b);
        }
    }
};

/* ============================
   TransaksiItem & Transaksi
   ============================ */
struct TransaksiItem {
    int menuId;
    string menuNama;
    int qty;
    double subtotal;
    TransaksiItem(int id = 0, const string &n = "", int q = 0, double s = 0.0) : menuId(id), menuNama(n), qty(q), subtotal(s) {}
    string serialize() const {
        stringstream ss;
        ss << menuId << "," << menuNama << "," << qty << "," << subtotal;
        return ss.str();
    }
    static TransaksiItem deserialize(const string &s) {
        stringstream ss(s);
        string a,b,c,d;
        getline(ss,a,','); getline(ss,b,','); getline(ss,c,','); getline(ss,d,',');
        TransaksiItem t;
        t.menuId = strToInt(a);
        t.menuNama = b;
        t.qty = strToInt(c);
        t.subtotal = strToDouble(d);
        return t;
    }
};

class Transaksi {
private:
    int id;
    string tanggal;
    vector<TransaksiItem> items;
    double total;
    string kasir;
    bool isMember;
    string memberName;
    double discountAmount;
public:
    Transaksi() : id(0), tanggal(today_date_str()), total(0.0), kasir(""), isMember(false), memberName(""), discountAmount(0.0) {}
    Transaksi(int _id, const string &_kasir) : id(_id), tanggal(today_date_str()), total(0.0), kasir(_kasir), isMember(false), memberName(""), discountAmount(0.0) {}
    void addItem(const TransaksiItem &it) {
        items.push_back(it);
        total += it.subtotal;
    }
    int getId() const { return id; }
    string getTanggal() const { return tanggal; }
    double getTotal() const { return total - discountAmount; } // after discount
    double getRawTotal() const { return total; }
    string getKasir() const { return kasir; }
    bool getIsMember() const { return isMember; }
    string getMemberName() const { return memberName; }
    double getDiscountAmount() const { return discountAmount; }

    void applyMember(const string &mname, double discountPercent) {
        isMember = true;
        memberName = mname;
        discountAmount = total * (discountPercent/100.0);
    }
    void display() const {
        cout << "Transaksi ID: " << id << " | Tanggal: " << tanggal << " | Kasir: " << kasir;
        if (isMember) cout << " | Member: " << memberName << " (diskon " << discountAmount << ")";
        cout << endl;
        cout << left << setw(4) << "No" << setw(6) << "ID" << setw(30) << "Nama" << setw(6) << "Qty" << setw(12) << "Subtotal" << endl;
        int no = 1;
        for (size_t i = 0; i < items.size(); ++i) {
            const TransaksiItem &it = items[i];
            cout << setw(4) << no++ << setw(6) << it.menuId << setw(30) << it.menuNama << setw(6) << it.qty << setw(12) << it.subtotal << endl;
        }
        cout << "SUBTOTAL: " << total << endl;
        if (discountAmount > 0.0) cout << "DISCOUNT: -" << discountAmount << endl;
        cout << "TOTAL BAYAR: " << getTotal() << endl;
    }
    string serialize() const {
        stringstream ss;
        ss << id << "|" << tanggal << "|" << total << "|" << kasir << "|" << (isMember ? "1" : "0") << "|" << memberName << "|" << discountAmount << "|";
        for (size_t i = 0; i < items.size(); ++i) {
            ss << items[i].serialize();
            if (i + 1 < items.size()) ss << ";";
        }
        return ss.str();
    }
    static Transaksi deserialize(const string &line) {
        stringstream ss(line);
        string token;
        vector<string> parts;
        while (getline(ss, token, '|')) parts.push_back(token);
        Transaksi tr;
        if (parts.size() >= 8) {
            tr.id = strToInt(parts[0]);
            tr.tanggal = parts[1];
            tr.total = strToDouble(parts[2]);
            tr.kasir = parts[3];
            tr.isMember = (parts[4] == "1");
            tr.memberName = parts[5];
            tr.discountAmount = strToDouble(parts[6]);
            string itemsStr = parts[7];
            stringstream is(itemsStr);
            string itkn;
            while (getline(is, itkn, ';')) {
                if (trim(itkn).empty()) continue;
                tr.items.push_back(TransaksiItem::deserialize(itkn));
            }
        }
        return tr;
    }

    // export struk to file
    void printStrukToFile(const string &folder = ".") const {
        string fname;
        {
            stringstream ss;
            ss << folder << "/struk_" << id << ".txt";
            fname = ss.str();
        }
        ofstream of(fname.c_str());
        of << "===== STRUK PEMBAYARAN SOLARIA =====\n";
        of << "ID Transaksi: " << id << "\n";
        of << "Tanggal: " << tanggal << "\n";
        of << "Kasir: " << kasir << "\n";
        if (isMember) of << "Member: " << memberName << "\n";
        of << "------------------------------------\n";
        of << left << setw(4) << "No" << setw(6) << "ID" << setw(30) << "Nama" << setw(6) << "Qty" << setw(12) << "Sub" << "\n";
        int no = 1;
        for (size_t i = 0; i < items.size(); ++i) {
            const TransaksiItem &it = items[i];
            of << setw(4) << no++ << setw(6) << it.menuId << setw(30) << it.menuNama << setw(6) << it.qty << setw(12) << it.subtotal << "\n";
        }
        of << "------------------------------------\n";
        of << "SUBTOTAL: " << total << "\n";
        if (discountAmount > 0.0) of << "DISKON: -" << discountAmount << "\n";
        of << "TOTAL BAYAR: " << getTotal() << "\n";
        of << "Terima kasih sudah belanja di Solaria!\n";
        of.close();
    }
};

/* ============================
   Member & Loyalty
   ============================ */
class Member {
public:
    string id;
    string nama;
    int points;
    double discountPercent; // default discount for members
    Member(): id(""), nama(""), points(0), discountPercent(5.0) {}
    Member(const string &_id, const string &_nama, int _p, double _d): id(_id), nama(_nama), points(_p), discountPercent(_d) {}
    string serialize() const {
        stringstream ss;
        ss << id << "|" << nama << "|" << points << "|" << discountPercent;
        return ss.str();
    }
    static Member deserialize(const string &line) {
        stringstream ss(line);
        string a,b,c,d;
        getline(ss,a,'|'); getline(ss,b,'|'); getline(ss,c,'|'); getline(ss,d,'|');
        Member m;
        m.id = a; m.nama = b; m.points = strToInt(c); m.discountPercent = strToDouble(d);
        return m;
    }
};

/* ============================
   ERPSystem - inti aplikasi
   ============================ */
class ERPSystem {
private:
    vector<Karyawan> daftarKaryawan;
    static const int MENU_CAP = 10;
    MenuItem menuStatic[MENU_CAP];
    BahanList bahanList;

    Transaksi *transaksiArr;
    int transaksiCount;
    int transaksiCapacity;

    TransHistory history;
    vector<Member> members;

    struct Cred { string username; string password; string role; };
    vector<Cred> credentials;

    int lastKaryawanId;
    int lastTransaksiId;

public:
    string currentUser;
    string currentRole;

    ERPSystem(): transaksiArr(NULL), transaksiCount(0), transaksiCapacity(0), lastKaryawanId(0), lastTransaksiId(0) {
        initDefaultMenu();
        resizeTransaksiArray(10);
        credentials.push_back({"admin","admin","admin"});
        credentials.push_back({"kasir","kasir","kasir"});
        // default member
        members.push_back(Member("M001","Ani",120,5.0));
        members.push_back(Member("M002","Dedi",30,5.0));
    }
    ~ERPSystem() { if (transaksiArr) delete[] transaksiArr; }

    /* ======= transaksi array dinamis ======= */
    void resizeTransaksiArray(int newcap) {
        if (newcap <= 0) newcap = 10;
        Transaksi *newArr = new Transaksi[newcap];
        for (int i = 0; i < transaksiCount && i < newcap; ++i) newArr[i] = transaksiArr[i];
        if (transaksiArr) delete[] transaksiArr;
        transaksiArr = newArr;
        transaksiCapacity = newcap;
    }
    void pushTransaksi(const Transaksi &t) {
        if (transaksiCount >= transaksiCapacity) {
            resizeTransaksiArray(transaksiCapacity * 2);
        }
        transaksiArr[transaksiCount++] = t;
        stringstream ss;
        ss << "ID:" << t.getId() << " Tgl:" << t.getTanggal() << " Total:" << t.getTotal();
        history.pushBack(t.getId(), ss.str());
    }
    bool removeTransaksiById(int id) {
        for (int i = 0; i < transaksiCount; ++i) {
            if (transaksiArr[i].getId() == id) {
                for (int j = i; j < transaksiCount - 1; ++j) transaksiArr[j] = transaksiArr[j+1];
                transaksiCount--;
                if (transaksiCount < transaksiCapacity / 4) resizeTransaksiArray(transaksiCapacity/2);
                return true;
            }
        }
        return false;
    }
    Transaksi* findTransaksiById(int id) {
        for (int i = 0; i < transaksiCount; ++i) if (transaksiArr[i].getId() == id) return &transaksiArr[i];
        return NULL;
    }
    vector<Transaksi> getTransaksiByDate(const string &date) const {
        vector<Transaksi> res;
        for (int i = 0; i < transaksiCount; ++i) {
            if (transaksiArr[i].getTanggal() == date) res.push_back(transaksiArr[i]);
        }
        return res;
    }
    vector<Transaksi> getAllTransaksi() const {
        vector<Transaksi> res;
        for (int i = 0; i < transaksiCount; ++i) res.push_back(transaksiArr[i]);
        return res;
    }

    /* ======= menu & init ======= */
    void initDefaultMenu() {
        menuStatic[0] = MenuItem(1, "Nasi Goreng Spesial", 32000);
        menuStatic[1] = MenuItem(2, "Soto Ayam", 28000);
        menuStatic[2] = MenuItem(3, "Ayam Geprek", 30000);
        menuStatic[3] = MenuItem(4, "Mie Ayam Bakso", 25000);
        menuStatic[4] = MenuItem(5, "Es Teh", 8000);
        menuStatic[5] = MenuItem(6, "Es Jeruk", 10000);
        menuStatic[6] = MenuItem(7, "Capcay", 27000);
        menuStatic[7] = MenuItem(8, "Paket Hemat", 42000);
        menuStatic[8] = MenuItem(9, "Tumis Kangkung", 22000);
        menuStatic[9] = MenuItem(10, "Kopi Susu", 12000);
    }
    void displayMenuStatic() const {
        cout << "=== Menu (Array Statis - 10 item) ===" << endl;
        cout << left << setw(4) << "No" << setw(6) << "ID" << setw(32) << "Nama" << setw(10) << "Harga" << setw(8) << "Tersedia" << endl;
        for (int i = 0; i < MENU_CAP; ++i) {
            cout << setw(4) << (i+1) << " ";
            menuStatic[i].display();
        }
    }
    MenuItem* getMenuById(int id) {
        for (int i = 0; i < MENU_CAP; ++i) if (menuStatic[i].getId() == id) return &menuStatic[i];
        return NULL;
    }
    void updateMenuItem(int id, const string &nama, double harga, bool tersedia) {
        MenuItem* m = getMenuById(id);
        if (m) { m->setNama(nama); m->setHarga(harga); m->setTersedia(tersedia); }
    }

    /* ======= karyawan ======= */
    void addKaryawan(const Karyawan &k) {
        daftarKaryawan.push_back(k);
        if (k.getId() > lastKaryawanId) lastKaryawanId = k.getId();
    }
    void listKaryawan() const {
        cout << "=== Daftar Karyawan ===" << endl;
        if (daftarKaryawan.empty()) { cout << "Belum ada karyawan." << endl; return; }
        for (size_t i = 0; i < daftarKaryawan.size(); ++i) {
            daftarKaryawan[i].display(); cout << endl;
        }
    }
    int generateKaryawanId() { return ++lastKaryawanId; }
    void saveKaryawanToFile(const string &filename) const {
        ofstream of(filename.c_str());
        for (size_t i = 0; i < daftarKaryawan.size(); ++i) of << daftarKaryawan[i].serialize() << endl;
        of.close();
    }
    void loadKaryawanFromFile(const string &filename) {
        ifstream in(filename.c_str());
        if (!in) return;
        daftarKaryawan.clear();
        string line;
        while (getline(in, line)) {
            if (trim(line).empty()) continue;
            daftarKaryawan.push_back(Karyawan::deserialize(line));
        }
        in.close();
        lastKaryawanId = 0;
        for (size_t i = 0; i < daftarKaryawan.size(); ++i) if (daftarKaryawan[i].getId() > lastKaryawanId) lastKaryawanId = daftarKaryawan[i].getId();
    }

    /* ======= bahan ======= */
    void insertBahan(const string &nama, int stok, const string &satuan) { bahanList.insert(nama, stok, satuan); }
    void displayBahan() const { bahanList.display(); }
    void updateStokBahan(const string &nama, int delta) { bahanList.updateStok(nama, delta); }
    void saveBahanToFile(const string &filename) const {
        ofstream of(filename.c_str());
        vector<string> lines = bahanList.serializeAll();
        for (size_t i = 0; i < lines.size(); ++i) of << lines[i] << endl;
        of.close();
    }
    void loadBahanFromFile(const string &filename) {
        ifstream in(filename.c_str());
        if (!in) return;
        vector<string> lines;
        string line;
        while (getline(in, line)) {
            if (trim(line).empty()) continue;
            lines.push_back(line);
        }
        in.close();
        bahanList.loadFrom(lines);
    }

    /* ======= transaksi id generator ======= */
    int generateTransaksiId() { return ++lastTransaksiId; }

    /* ======= create transaksi interactive ======= */
    void createTransaksiInteractive(const string &kasirName) {
        int id = generateTransaksiId();
        Transaksi t(id, kasirName);
        cout << "Membuat transaksi baru. ID: " << id << endl;

        // tanya apakah member
        cout << "Apakah pelanggan member? (1=ya/0=tidak): "; int isM; cin >> isM;
        string memberId = "";
        if (isM == 1) {
            cout << "Masukkan ID member: "; cin >> memberId;
            Member *m = findMemberById(memberId);
            if (m) {
                cout << "Member ditemukan: " << m->nama << " | Points: " << m->points << " | Diskon: " << m->discountPercent << "%\n";
            } else {
                cout << "Member tidak ditemukan. Lanjut tanpa diskon.\n";
                memberId = "";
            }
        }

        while (true) {
            displayMenuStatic();
            cout << "Masukkan ID menu yang dibeli (0 untuk selesai): ";
            int idmenu; cin >> idmenu;
            if (idmenu == 0) break;
            MenuItem* m = getMenuById(idmenu);
            if (!m) { cout << "Menu tidak ditemukan." << endl; continue; }
            if (!m->isTersedia()) { cout << "Menu tidak tersedia." << endl; continue; }
            cout << "Jumlah qty: "; int qty; cin >> qty;
            if (qty <= 0) { cout << "Qty invalid." << endl; continue; }
            double subtotal = m->getHarga() * qty;
            TransaksiItem it(m->getId(), m->getNama(), qty, subtotal);
            t.addItem(it);
            cout << "Item ditambahkan: " << m->getNama() << " x" << qty << " Sub: " << subtotal << endl;
            // update stok bahan sederhana: (dummy) -> di sini bisa panggil update stok berdasarkan resep (tidak diimplementasi)
        }

        cout << "SUBTOTAL transaksi: " << t.getRawTotal() << endl;

        // jika member, apply discount
        if (!memberId.empty()) {
            Member *mm = findMemberById(memberId);
            if (mm) {
                t.applyMember(mm->nama, mm->discountPercent);
                // tambahkan points: misal 1 point per 1000 rupiah
                int givenPoints = (int)(t.getTotal() / 1000);
                mm->points += givenPoints;
                cout << "Member " << mm->nama << " mendapatkan " << givenPoints << " points. Total points sekarang: " << mm->points << endl;
            }
        }

        cout << "Total (setelah diskon jika ada): " << t.getTotal() << endl;
        cout << "Masukkan jumlah bayar: "; double bayar; cin >> bayar;
        if (bayar < t.getTotal()) {
            cout << "Pembayaran kurang! Transaksi dibatalkan." << endl;
            return;
        }
        double kembalian = bayar - t.getTotal();
        cout << "Kembalian: " << kembalian << endl;

        // simpan transaksi, print struk
        pushTransaksi(t);
        t.printStrukToFile("."); // buat struk_<id>.txt
        cout << "Transaksi disimpan dan struk dicetak (file struk_<id>.txt)." << endl;
    }

    /* ======= list transaksi ======= */
    void listAllTransaksi() const {
        cout << "=== Semua Transaksi ===" << endl;
        if (transaksiCount == 0) { cout << "Belum ada transaksi." << endl; return; }
        for (int i = 0; i < transaksiCount; ++i) {
            transaksiArr[i].display();
            cout << "---------------------------" << endl;
        }
    }

    /* ======= simpan & load transaksi ======= */
    void saveTransaksiToFile(const string &filename) const {
        ofstream of(filename.c_str());
        for (int i = 0; i < transaksiCount; ++i) of << transaksiArr[i].serialize() << endl;
        of.close();
    }
    void loadTransaksiFromFile(const string &filename) {
        ifstream in(filename.c_str());
        if (!in) return;
        transaksiCount = 0;
        string line;
        while (getline(in, line)) {
            if (trim(line).empty()) continue;
            Transaksi t = Transaksi::deserialize(line);
            pushTransaksi(t);
        }
        in.close();
        lastTransaksiId = 0;
        for (int i = 0; i < transaksiCount; ++i) if (transaksiArr[i].getId() > lastTransaksiId) lastTransaksiId = transaksiArr[i].getId();
    }

    /* ======= history ======= */
    void saveHistoryToFile(const string &filename) const {
        ofstream of(filename.c_str());
        vector<string> lines = history.serializeAll();
        for (size_t i = 0; i < lines.size(); ++i) of << lines[i] << endl;
        of.close();
    }
    void loadHistoryFromFile(const string &filename) {
        ifstream in(filename.c_str());
        if (!in) return;
        vector<string> lines;
        string line;
        while (getline(in, line)) {
            if (trim(line).empty()) continue;
            lines.push_back(line);
        }
        in.close();
        history.loadFrom(lines);
    }

    /* ======= login ======= */
    bool loginPrompt() {
        cout << "Login - Masukkan username: ";
        string user; cin >> user;
        cout << "Masukkan password: ";
        string pass; cin >> pass;
        for (size_t i = 0; i < credentials.size(); ++i) {
            const Cred &c = credentials[i];
            if (c.username == user && c.password == pass) {
                currentUser = user;
                currentRole = c.role;
                cout << "Login sukses. Role: " << currentRole << endl;
                return true;
            }
        }
        cout << "Login gagal." << endl;
        return false;
    }
    void addCredential(const string &u, const string &p, const string &role) { credentials.push_back({u,p,role}); }

    /* ======= laporan rekursif & util ======= */
    double sumPendapatanRekursif(int n) const {
        if (n <= 0) return 0.0;
        return sumPendapatanRekursif(n-1) + transaksiArr[n-1].getTotal();
    }
    double sumPendapatanVectorRec(const vector<Transaksi> &v, int n) const {
        if (n <= 0) return 0.0;
        return sumPendapatanVectorRec(v, n-1) + v[n-1].getTotal();
    }
    double laporanPendapatanPerTanggal(const string &tanggal) const {
        double s = 0;
        for (int i = 0; i < transaksiCount; ++i) if (transaksiArr[i].getTanggal() == tanggal) s += transaksiArr[i].getTotal();
        return s;
    }
    double laporanPendapatanPerBulan(const string &monthPrefix) const {
        double s = 0;
        for (int i = 0; i < transaksiCount; ++i) {
            if (transaksiArr[i].getTanggal().rfind(monthPrefix, 0) == 0) s += transaksiArr[i].getTotal();
        }
        return s;
    }
    void tampilkanPendapatanBanyakTanggalRec(const vector<string> &dates, int idx) const {
        if (idx >= (int)dates.size()) return;
        double v = laporanPendapatanPerTanggal(dates[idx]);
        cout << "Tanggal " << dates[idx] << " => " << v << endl;
        tampilkanPendapatanBanyakTanggalRec(dates, idx+1);
    }

    /* ======= export laporan ke CSV ======= */
    void exportTransaksiToCSV(const string &filename) const {
        ofstream of(filename.c_str());
        of << "id,tanggal,kasir,is_member,member_name,discount_amount,total\n";
        for (int i = 0; i < transaksiCount; ++i) {
            const Transaksi &t = transaksiArr[i];
            of << t.getId() << "," << t.getTanggal() << "," << t.getKasir() << "," << (t.getIsMember() ? "1":"0") << "," << t.getMemberName() << "," << t.getDiscountAmount() << "," << t.getTotal() << "\n";
        }
        of.close();
    }

    /* ======= members ======= */
    void saveMembersToFile(const string &filename) const {
        ofstream of(filename.c_str());
        for (size_t i = 0; i < members.size(); ++i) of << members[i].serialize() << endl;
        of.close();
    }
    void loadMembersFromFile(const string &filename) {
        ifstream in(filename.c_str());
        if (!in) return;
        members.clear();
        string line;
        while (getline(in, line)) {
            if (trim(line).empty()) continue;
            members.push_back(Member::deserialize(line));
        }
        in.close();
    }
    Member* findMemberById(const string &id) {
        for (size_t i = 0; i < members.size(); ++i) {
            if (members[i].id == id) return &members[i];
        }
        return NULL;
    }
    void listMembers() const {
        cout << "=== Daftar Member ===" << endl;
        if (members.empty()) { cout << "Belum ada member." << endl; return; }
        cout << left << setw(8) << "ID" << setw(20) << "Nama" << setw(8) << "Points" << setw(8) << "Diskon(%)" << endl;
        for (size_t i = 0; i < members.size(); ++i) {
            cout << setw(8) << members[i].id << setw(20) << members[i].nama << setw(8) << members[i].points << setw(8) << members[i].discountPercent << endl;
        }
    }
    void addMemberInteractive() {
        string id, name; int p; double d;
        cout << "ID member: "; cin >> id;
        if (findMemberById(id)) { cout << "ID sudah ada.\n"; return; }
        cout << "Nama: "; cin >> ws; getline(cin, name);
        cout << "Points awal: "; cin >> p;
        cout << "Diskon(%) default: "; cin >> d;
        members.push_back(Member(id, name, p, d));
        cout << "Member ditambahkan.\n";
    }

    /* ======= save/load semua file ======= */
    void saveAllToFiles() const {
        saveKaryawanToFile("karyawan.txt");
        saveMenuToFile("menu.txt");
        saveBahanToFile("bahan.txt");
        saveTransaksiToFile("transaksi.txt");
        saveHistoryToFile("history.txt");
        saveMembersToFile("members.txt");
        cout << "Semua data disimpan ke file." << endl;
    }
    void loadAllFromFiles() {
        loadKaryawanFromFile("karyawan.txt");
        loadMenuFromFile("menu.txt");
        loadBahanFromFile("bahan.txt");
        loadTransaksiFromFile("transaksi.txt");
        loadHistoryFromFile("history.txt");
        loadMembersFromFile("members.txt");
        cout << "Semua data dimuat dari file (jika ada)." << endl;
    }

    /* ======= menu CLI untuk admin ======= */
    void menuAdminLoop() {
        while (true) {
            cout << "\n=== MENU ADMIN ===\n";
            cout << "1. Kelola karyawan\n";
            cout << "2. Kelola bahan baku\n";
            cout << "3. Kelola menu (statis)\n";
            cout << "4. Lihat transaksi & riwayat\n";
            cout << "5. Laporan (rekursif)\n";
            cout << "6. Kelola member & loyalty\n";
            cout << "7. Save semua ke file\n";
            cout << "8. Load semua dari file\n";
            cout << "9. Export transaksi ke CSV\n";
            cout << "0. Logout\n";
            cout << "Pilih: ";
            int pil; cin >> pil;
            if (pil == 0) { currentRole = ""; currentUser = ""; break; }
            switch (pil) {
                case 1: menuKelolaKaryawan(); break;
                case 2: menuKelolaBahan(); break;
                case 3: menuKelolaMenuStatis(); break;
                case 4: { listAllTransaksi(); history.displayForward(); history.displayBackward(); break; }
                case 5: menuLaporan(); break;
                case 6: menuKelolaMember(); break;
                case 7: saveAllToFiles(); break;
                case 8: loadAllFromFiles(); break;
                case 9: {
                    string fn; cout << "Nama file CSV: "; cin >> fn;
                    exportTransaksiToCSV(fn);
                    cout << "Export selesai: " << fn << endl;
                    break;
                }
                default: cout << "Pilihan tidak valid." << endl;
            }
        }
    }

    /* ======= menu CLI untuk kasir ======= */
    void menuKasirLoop() {
        while (true) {
            cout << "\n=== MENU KASIR ===\n";
            cout << "1. Buat transaksi\n";
            cout << "2. Lihat transaksi\n";
            cout << "3. Laporan singkat hari ini (rekursif)\n";
            cout << "0. Logout\n";
            cout << "Pilih: ";
            int pil; cin >> pil;
            if (pil == 0) { currentRole = ""; currentUser = ""; break; }
            switch (pil) {
                case 1: createTransaksiInteractive(currentUser); break;
                case 2: listAllTransaksi(); break;
                case 3: {
                    string t = today_date_str();
                    cout << "Pendapatan hari ini (" << t << "): " << laporanPendapatanPerTanggal(t) << endl;
                    break;
                }
                default: cout << "Pilihan tidak valid." << endl;
            }
        }
    }

    /* ======= submenus ======= */
    void menuKelolaKaryawan() {
        while (true) {
            cout << "\n--- Kelola Karyawan ---\n";
            cout << "1. Tambah karyawan\n";
            cout << "2. List karyawan\n";
            cout << "3. Save karyawan ke file\n";
            cout << "4. Load karyawan dari file\n";
            cout << "0. Kembali\n";
            cout << "Pilih: ";
            int p; cin >> p;
            if (p == 0) break;
            if (p == 1) {
                int id = generateKaryawanId();
                string nama, posisi, alamat, tel;
                double gaji;
                cout << "Nama: "; cin.ignore(); getline(cin, nama);
                cout << "Posisi (admin/kasir/dapur): "; getline(cin, posisi);
                cout << "Alamat: "; getline(cin, alamat);
                cout << "Telepon: "; getline(cin, tel);
                cout << "Gaji: "; cin >> gaji;
                Karyawan k(id, nama, posisi, gaji, alamat, tel);
                addKaryawan(k);
                cout << "Karyawan ditambahkan dengan ID " << id << endl;
            } else if (p == 2) listKaryawan();
            else if (p == 3) { saveKaryawanToFile("karyawan.txt"); cout << "Tersimpan." << endl; }
            else if (p == 4) { loadKaryawanFromFile("karyawan.txt"); cout << "Dimuat." << endl; }
            else cout << "Pilihan salah." << endl;
        }
    }

    void menuKelolaBahan() {
        while (true) {
            cout << "\n--- Kelola Bahan Baku ---\n";
            cout << "1. Tambah bahan (insert)\n";
            cout << "2. Update stok (masuk/keluar)\n";
            cout << "3. Hapus bahan\n";
            cout << "4. Tampilkan bahan\n";
            cout << "5. Save bahan ke file\n";
            cout << "6. Load bahan dari file\n";
            cout << "0. Kembali\n";
            cout << "Pilih: ";
            int p; cin >> p;
            if (p == 0) break;
            if (p == 1) {
                string nama, satuan; int stok;
                cout << "Nama bahan: "; cin.ignore(); getline(cin, nama);
                cout << "Satuan (kg/pcs/l): "; getline(cin, satuan);
                cout << "Stok awal: "; cin >> stok;
                insertBahan(nama, stok, satuan);
                cout << "Bahan ditambahkan." << endl;
            } else if (p == 2) {
                string nama; int delta;
                cout << "Nama bahan: "; cin.ignore(); getline(cin, nama);
                cout << "Delta stok (positif masuk, negatif keluar): "; cin >> delta;
                if (!bahanList.updateStok(nama, delta)) cout << "Bahan tidak ditemukan." << endl;
                else cout << "Stok updated." << endl;
            } else if (p == 3) {
                string nama; cout << "Nama bahan: "; cin.ignore(); getline(cin, nama);
                if (bahanList.remove(nama)) cout << "Terhapus." << endl; else cout << "Tidak ada." << endl;
            } else if (p == 4) displayBahan();
            else if (p == 5) { saveBahanToFile("bahan.txt"); cout << "Tersimpan." << endl; }
            else if (p == 6) { loadBahanFromFile("bahan.txt"); cout << "Dimuat." << endl; }
            else cout << "Pilihan salah." << endl;
        }
    }

    void menuKelolaMenuStatis() {
        while (true) {
            cout << "\n--- Kelola Menu (Statis 10 item) ---\n";
            cout << "1. Tampilkan menu\n";
            cout << "2. Update menu (by ID)\n";
            cout << "3. Save menu ke file\n";
            cout << "4. Load menu dari file\n";
            cout << "0. Kembali\n";
            cout << "Pilih: ";
            int p; cin >> p;
            if (p == 0) break;
            if (p == 1) displayMenuStatic();
            else if (p == 2) {
                int id; cout << "Masukkan ID menu: "; cin >> id;
                MenuItem *m = getMenuById(id);
                if (!m) { cout << "Menu ID tidak ditemukan." << endl; continue; }
                string nama; double harga; int ter;
                cout << "Nama baru: "; cin.ignore(); getline(cin, nama);
                cout << "Harga baru: "; cin >> harga;
                cout << "Tersedia? (1=ya,0=tidak): "; cin >> ter;
                updateMenuItem(id, nama, harga, ter==1);
                cout << "Diupdate." << endl;
            } else if (p == 3) { saveMenuToFile("menu.txt"); cout << "Tersimpan." << endl; }
            else if (p == 4) { loadMenuFromFile("menu.txt"); cout << "Dimuat." << endl; }
            else cout << "Pilihan salah." << endl;
        }
    }

    void menuKelolaMember() {
        while (true) {
            cout << "\n--- Kelola Member & Loyalty ---\n";
            cout << "1. List member\n";
            cout << "2. Tambah member\n";
            cout << "3. Save member ke file\n";
            cout << "4. Load member dari file\n";
            cout << "0. Kembali\n";
            cout << "Pilih: ";
            int p; cin >> p;
            if (p == 0) break;
            if (p == 1) listMembers();
            else if (p == 2) addMemberInteractive();
            else if (p == 3) { saveMembersToFile("members.txt"); cout << "Tersimpan.\n"; }
            else if (p == 4) { loadMembersFromFile("members.txt"); cout << "Dimuat.\n"; }
            else cout << "Pilihan salah.\n";
        }
    }

    void menuLaporan() {
        while (true) {
            cout << "\n--- Menu Laporan (rekursif contoh) ---\n";
            cout << "1. Total pendapatan (rekursif seluruh transaksi)\n";
            cout << "2. Pendapatan per tanggal (input tanggal)\n";
            cout << "3. Pendapatan per bulan (YYYY-MM)\n";
            cout << "4. Tampilkan pendapatan beberapa tanggal (rekursif)\n";
            cout << "0. Kembali\n";
            cout << "Pilih: ";
            int p; cin >> p;
            if (p == 0) break;
            if (p == 1) {
                double total = sumPendapatanRekursif(transaksiCount);
                cout << "Total pendapatan (rekursif) = " << total << endl;
            } else if (p == 2) {
                string t; cout << "Tanggal (YYYY-MM-DD): "; cin >> t;
                cout << "Pendapatan " << t << " = " << laporanPendapatanPerTanggal(t) << endl;
            } else if (p == 3) {
                string m; cout << "Bulan (YYYY-MM): "; cin >> m;
                cout << "Pendapatan bulan " << m << " = " << laporanPendapatanPerBulan(m) << endl;
            } else if (p == 4) {
                int n; cout << "Berapa tanggal? "; cin >> n;
                vector<string> dates;
                for (int i = 0; i < n; ++i) {
                    string d; cout << "Tanggal ke-" << (i+1) << " (YYYY-MM-DD): "; cin >> d;
                    dates.push_back(d);
                }
                tampilkanPendapatanBanyakTanggalRec(dates, 0);
            } else cout << "Pilihan salah." << endl;
        }
    }

    /* ======= save/load menu ======= */
    void saveMenuToFile(const string &filename) const {
        ofstream of(filename.c_str());
        for (int i = 0; i < MENU_CAP; ++i) of << menuStatic[i].serialize() << endl;
        of.close();
    }
    void loadMenuFromFile(const string &filename) {
        ifstream in(filename.c_str());
        if (!in) return;
        string line; int idx = 0;
        while (getline(in, line) && idx < MENU_CAP) {
            if (trim(line).empty()) continue;
            menuStatic[idx] = MenuItem::deserialize(line);
            idx++;
        }
        in.close();
    }

    /* ======= tampilkan ringkasan pendapatan ======= */
    void tampilkanRingkasanPendapatan() {
        double total = sumPendapatanRekursif(transaksiCount);
        cout << "Total Pendapatan (rekursif): Rp " << fixed << setprecision(2) << total << endl;
    }

    /* ======= UI utama (gabungan) ======= */
    void start() {
        cout << "Selamat datang di Solaria ERP v3 - CLI\n";
        loadAllFromFiles();
        // contoh data awal kalau file kosong
        if (daftarKaryawan.empty()) {
            addKaryawan(Karyawan(1, "Andi", "admin", 5000000, "Jakarta", "081234"));
            addKaryawan(Karyawan(2, "Budi", "kasir", 3000000, "Jakarta", "082233"));
        }
        if (transaksiCount == 0) {
            // contoh transaksi
            Transaksi t1(generateTransaksiId(), "kasir");
            t1.addItem(TransaksiItem(1, "Nasi Goreng Spesial", 2, 32000*2));
            t1.addItem(TransaksiItem(5, "Es Teh", 2, 8000*2));
            pushTransaksi(t1);

            Transaksi t2(generateTransaksiId(), "kasir");
            t2.addItem(TransaksiItem(3, "Ayam Geprek", 1, 30000));
            t2.addItem(TransaksiItem(6, "Es Jeruk", 1, 10000));
            pushTransaksi(t2);
        }

        while (true) {
            cout << "\n--- Halaman utama ---\n";
            cout << "1. Login\n";
            cout << "2. Exit\n";
            cout << "Pilih: ";
            int p; cin >> p;
            if (p == 2) {
                cout << "Keluar. Simpan data? (1=iya/0=tidak): "; int s; cin >> s;
                if (s==1) saveAllToFiles();
                break;
            }
            if (p == 1) {
                if (!loginPrompt()) continue;
                if (currentRole == "admin") menuAdminLoop();
                else if (currentRole == "kasir") menuKasirLoop();
                else {
                    cout << "Role tidak dikenali, logout." << endl;
                    currentRole = ""; currentUser = "";
                }
            }
        }
    }
};

/* ============================
   main()
   ============================ */
int main() {
    srand((unsigned int)time(NULL));

    ERPSystem erp;
    erp.start();
    cout << "Program selesai. Bye!" << endl;
    system("pause"); // agar jendela tidak langsung tertutup
    return 0;
}


