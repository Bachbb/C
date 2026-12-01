#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const ll MOD = 1e9 + 7;

// ============================================================================
// PHẦN 1: TỔ CHỨC CHƯƠNG TRÌNH VỚI HÀM
// Dùng cho: Số nguyên tố, Sàng NT, ƯCLN/BCNN, Thuận nghịch, Fibonacci,
//           Phân tích thừa số NT, Lũy thừa chia dư, Tổng chữ số...
// ============================================================================
namespace Bai1_Ham {

// 1. Dạng bài: Kiểm tra số nguyên tố (VD: Cho số N, in YES/NO)
bool kiemTraNguyenTo(ll n) {
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    for (ll i = 5; i * i <= n; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}

// 2. Dạng bài: Liệt kê / Đếm số nguyên tố <= N (Sàng Eratosthenes)
vector<bool> sangNguyenTo(int maxN) {
    vector<bool> prime(maxN + 1, true);
    prime[0] = prime[1] = false;
    for (int i = 2; 1LL * i * i <= maxN; i++) {
        if (prime[i]) {
            for (int j = i * i; j <= maxN; j += i) {
                prime[j] = false;
            }
        }
    }
    return prime;
}

// 3. Dạng bài: Tìm Ước chung lớn nhất (ƯCLN) & Bội chung nhỏ nhất (BCNN)
ll uocChungLonNhat(ll a, ll b) {
    while (b != 0) {
        ll r = a % b;
        a = b;
        b = r;
    }
    return a;
}

ll boiChungNhoNhat(ll a, ll b) {
    if (a == 0 || b == 0) return 0;
    return (a / uocChungLonNhat(a, b)) * b; // Chia trước nhân sau tránh tràn số
}

// 4. Dạng bài: Kiểm tra số thuận nghịch (VD: 12321 -> YES)
bool kiemTraThuanNghich(ll n) {
    ll rev = 0, tmp = n;
    while (tmp > 0) {
        rev = rev * 10 + tmp % 10;
        tmp /= 10;
    }
    return rev == n;
}

// 5. Dạng bài: Tính tổng các chữ số của N
int tongChuSo(ll n) {
    int sum = 0;
    while (n > 0) {
        sum += n % 10;
        n /= 10;
    }
    return sum;
}

// 6. Dạng bài: Phân tích thừa số nguyên tố (VD: 60 -> 2^2 3^1 5^1)
void phanTichThuaSoNT(ll n) {
    for (ll i = 2; i * i <= n; i++) {
        if (n % i == 0) {
            int cnt = 0;
            while (n % i == 0) {
                cnt++;
                n /= i;
            }
            cout << i << "^" << cnt << " ";
        }
    }
    if (n > 1) cout << n << "^1";
    cout << "\n";
}

// 7. Dạng bài: Kiểm tra số Fibonacci (VD: 0, 1, 1, 2, 3, 5, 8... -> YES)
bool kiemTraFibonacci(ll n) {
    if (n == 0 || n == 1) return true;
    ll f0 = 0, f1 = 1;
    while (f1 < n) {
        ll fn = f0 + f1;
        f0 = f1;
        f1 = fn;
    }
    return f1 == n;
}

// 8. Dạng bài: Tính lũy thừa chia dư (a^b % mod)
//    Áp dụng cho các bài: "Tính a mũ b chia dư cho 10^9 + 7" hoặc "(x^y) % p"
//    Ví dụ: a = 2, b = 1000000000 -> gọi tinhLuyThuaChiaDu(2, 1000000000, MOD)
ll tinhLuyThuaChiaDu(ll a, ll b, ll mod = MOD) {
    ll res = 1;
    a %= mod;
    while (b > 0) {
        if (b & 1) res = (res * a) % mod; // Nếu b lẻ thì nhân thêm a vào kết quả
        a = (a * a) % mod;                // Bình phương cơ số
        b >>= 1;                          // Chia đôi số mũ (b /= 2)
    }
    return res;
}

void runTemplate() {
    int t;
    cin >> t;
    while (t--) {
        // Ví dụ 1: Bài kiểm tra số nguyên tố
        ll n;
        cin >> n;
        cout << (kiemTraNguyenTo(n) ? "YES\n" : "NO\n");

        // Ví dụ 2: Bài tính lũy thừa chia dư a^b % mod
        // ll a, b;
        // cin >> a >> b;
        // cout << tinhLuyThuaChiaDu(a, b, MOD) << "\n";
    }
}

} // namespace Bai1_Ham

// ============================================================================
// PHẦN 2: ỨNG DỤNG STL (vector, set, map, pair, sort, lower_bound...)
// Dùng cho: Đếm tần suất, lọc trùng, hợp/giao 2 mảng, sắp xếp nhiều tiêu chí,
//           tìm kiếm nhị phân trên mảng...
// ============================================================================
namespace Bai2_STL {

// Sắp xếp pair: ưu tiên second giảm dần, nếu bằng thì first tăng dần
bool cmpPair(const pair<int, int> &a, const pair<int, int> &b) {
    if (a.second != b.second) return a.second > b.second;
    return a.first < b.first;
}

void demTanSuat() {
    int n;
    cin >> n;
    vector<int> a(n);
    map<int, int> mp; // Tự sắp xếp key tăng dần
    for (int i = 0; i < n; i++) {
        cin >> a[i];
        mp[a[i]]++;
    }

    // Cách 1: In theo thứ tự xuất hiện ban đầu (không lặp lại)
    for (int x : a) {
        if (mp[x] > 0) {
            cout << x << " " << mp[x] << "\n";
            mp[x] = 0;
        }
    }

    // Cách 2: Sắp xếp theo tần suất bằng vector<pair>
    // vector<pair<int, int>> v(mp.begin(), mp.end());
    // sort(v.begin(), v.end(), cmpPair);
}

void hopVaGiaoHaiMang() {
    int n, m;
    cin >> n >> m;
    set<int> hop, sA, giao;
    for (int i = 0; i < n; i++) {
        int x; cin >> x;
        hop.insert(x);
        sA.insert(x);
    }
    for (int i = 0; i < m; i++) {
        int x; cin >> x;
        hop.insert(x);
        if (sA.count(x)) giao.insert(x);
    }
    for (int x : hop) cout << x << " ";
    cout << "\n";
    for (int x : giao) cout << x << " ";
    cout << "\n";
}

void timKiemNhiPhan() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    sort(a.begin(), a.end());

    // Phần tử đầu tiên >= k
    auto it1 = lower_bound(a.begin(), a.end(), k);
    // Phần tử đầu tiên > k
    auto it2 = upper_bound(a.begin(), a.end(), k);
    int soLanXuatHienK = it2 - it1;
    cout << soLanXuatHienK << "\n";
}

} // namespace Bai2_STL

// ============================================================================
// PHẦN 3: XỬ LÝ XÂU KÝ TỰ (string, stringstream, BigInt)
// Dùng cho: Chuẩn hóa họ tên, tạo email PTIT, chuẩn hóa ngày sinh,
//           tách từ, đếm tần suất, cộng/trừ/chia dư số nguyên lớn...
// ============================================================================
namespace Bai3_Xau {

string toLowerStr(string s) {
    for (char &c : s) c = tolower(c);
    return s;
}

string toUpperStr(string s) {
    for (char &c : s) c = toupper(c);
    return s;
}

string chuanHoaTu(string s) {
    if (s.empty()) return "";
    s[0] = toupper(s[0]);
    for (int i = 1; i < (int)s.size(); i++) s[i] = tolower(s[i]);
    return s;
}

// Chuẩn hóa họ tên: "  nGUYEn   vAn   a  " -> "Nguyen Van A"
string chuanHoaTen(const string &s) {
    stringstream ss(s);
    string word, res = "";
    while (ss >> word) {
        if (!res.empty()) res += " ";
        res += chuanHoaTu(word);
    }
    return res;
}

// Tách các từ trong xâu vào vector
vector<string> tachTu(const string &s) {
    stringstream ss(s);
    string word;
    vector<string> words;
    while (ss >> word) words.push_back(word);
    return words;
}

// Tạo email PTIT: "Nguyen Van Nam" -> "namnv@ptit.edu.vn" (có xử lý trùng)
void taoEmailPTIT() {
    int n;
    cin >> n;
    map<string, int> demEmail;
    while (n--) {
        string s;
        getline(cin >> ws, s);
        vector<string> w = tachTu(toLowerStr(s));
        if (w.empty()) continue;

        string prefix = w.back(); // Tên
        for (int i = 0; i < (int)w.size() - 1; i++) {
            prefix += w[i][0]; // Chữ cái đầu họ & đệm
        }
        demEmail[prefix]++;
        if (demEmail[prefix] > 1) prefix += to_string(demEmail[prefix]);
        cout << prefix << "@ptit.edu.vn\n";
    }
}

// Chuẩn hóa ngày sinh "2/3/2004" -> "02/03/2004"
string chuanHoaNgay(string s) {
    if (s.size() >= 2 && s[1] == '/') s = "0" + s;
    if (s.size() >= 5 && s[4] == '/') s.insert(3, "0");
    return s;
}

// Đổi "dd/mm/yyyy" -> "yyyymmdd" để so sánh tuổi (nhỏ hơn = già hơn)
string keyNgaySinh(string s) {
    s = chuanHoaNgay(s);
    return s.substr(6, 4) + s.substr(3, 2) + s.substr(0, 2);
}

// Cộng 2 số nguyên lớn không âm
string addBig(string a, string b) {
    string res = "";
    int i = (int)a.size() - 1, j = (int)b.size() - 1, carry = 0;
    while (i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0) sum += a[i--] - '0';
        if (j >= 0) sum += b[j--] - '0';
        res.push_back(char(sum % 10 + '0'));
        carry = sum / 10;
    }
    reverse(res.begin(), res.end());
    return res;
}

// Số nguyên lớn chia lấy dư cho số nguyên m
ll modBig(const string &a, ll m) {
    ll res = 0;
    for (char c : a) {
        res = (res * 10 + (c - '0')) % m;
    }
    return res;
}

} // namespace Bai3_Xau

// ============================================================================
// PHẦN 4: CẤU TRÚC – MẢNG CẤU TRÚC (struct)
// Dùng cho: Đề cho sẵn main() với nhap(ds, N); sapxep(ds, N); in(ds, N);
//           Tự đánh mã tăng dần, chuẩn hóa, lọc & sắp xếp nhiều tiêu chí.
// ============================================================================
namespace Bai4_Struct {

struct SinhVien {
    string ma, ten, lop, ns;
    double gpa;
};

string taoMa(const string &prefix, int stt, int width = 3) {
    ostringstream oss;
    oss << prefix << setw(width) << setfill('0') << stt;
    return oss.str();
}

void nhap(SinhVien ds[], int n) {
    for (int i = 0; i < n; i++) {
        ds[i].ma = taoMa("B20DCCN", i + 1, 3);
        getline(cin >> ws, ds[i].ten);
        ds[i].ten = Bai3_Xau::chuanHoaTen(ds[i].ten);
        cin >> ds[i].lop >> ds[i].ns >> ds[i].gpa;
        ds[i].ns = Bai3_Xau::chuanHoaNgay(ds[i].ns);
    }
}

// Tiêu chí sắp xếp: GPA giảm dần, nếu bằng thì mã tăng dần
bool cmp(const SinhVien &a, const SinhVien &b) {
    if (a.gpa != b.gpa) return a.gpa > b.gpa;
    return a.ma < b.ma;
}

void sapxep(SinhVien ds[], int n) {
    sort(ds, ds + n, cmp);
}

void in(SinhVien ds[], int n) {
    for (int i = 0; i < n; i++) {
        cout << ds[i].ma << " " << ds[i].ten << " "
             << ds[i].lop << " " << ds[i].ns << " "
             << fixed << setprecision(2) << ds[i].gpa << "\n";
    }
}

void mainMau() {
    SinhVien ds[50];
    int N;
    cin >> N;
    nhap(ds, N);
    sapxep(ds, N);
    in(ds, N);
}

} // namespace Bai4_Struct

// ============================================================================
// PHẦN 5: ĐỐI TƯỢNG – MẢNG ĐỐI TƯỢNG (class + Operator Overloading)
// Dùng cho: Class có static đếm mã tự động, friend >> / <<, operator <,
//           hoặc nạp chồng toán tử + (Phân số, Số phức, Ma trận).
// ============================================================================
namespace Bai5_Class {

class SinhVien {
private:
    string ma, ten, lop, ns;
    double gpa;
    static int dem;

public:
    SinhVien() : ma(""), ten(""), lop(""), ns(""), gpa(0) {}

    string getLop() const { return lop; }
    double getGpa() const { return gpa; }

    friend istream& operator >> (istream &in, SinhVien &a) {
        dem++;
        ostringstream oss;
        oss << "B20DCCN" << setw(3) << setfill('0') << dem;
        a.ma = oss.str();

        getline(in >> ws, a.ten);
        a.ten = Bai3_Xau::chuanHoaTen(a.ten);
        in >> a.lop >> a.ns >> a.gpa;
        a.ns = Bai3_Xau::chuanHoaNgay(a.ns);
        return in;
    }

    friend ostream& operator << (ostream &out, const SinhVien &a) {
        out << a.ma << " " << a.ten << " " << a.lop << " " << a.ns << " "
            << fixed << setprecision(2) << a.gpa << "\n";
        return out;
    }

    bool operator < (const SinhVien &other) const {
        if (this->gpa != other.gpa) return this->gpa > other.gpa;
        return this->ma < other.ma;
    }
};

int SinhVien::dem = 0; // BẮT BUỘC khởi tạo biến static ngoài class

void sapxep(SinhVien ds[], int N) {
    sort(ds, ds + N);
}

// Mẫu class Phân Số (hay gặp ở dạng nạp chồng toán tử +)
class PhanSo {
private:
    ll tu, mau;
public:
    PhanSo(ll t = 0, ll m = 1) : tu(t), mau(m) {}

    void rutgon() {
        ll g = Bai1_Ham::uocChungLonNhat(abs(tu), abs(mau));
        tu /= g;
        mau /= g;
        if (mau < 0) {
            tu = -tu;
            mau = -mau;
        }
    }

    friend istream& operator >> (istream &in, PhanSo &p) {
        in >> p.tu >> p.mau;
        return in;
    }

    friend ostream& operator << (ostream &out, const PhanSo &p) {
        out << p.tu << "/" << p.mau;
        return out;
    }

    PhanSo operator + (const PhanSo &other) const {
        ll m = Bai1_Ham::boiChungNhoNhat(this->mau, other.mau);
        ll t = this->tu * (m / this->mau) + other.tu * (m / other.mau);
        PhanSo res(t, m);
        res.rutgon();
        return res;
    }
};

void mainMau() {
    SinhVien ds[50];
    int N;
    cin >> N;
    for (int i = 0; i < N; i++) cin >> ds[i];
    sapxep(ds, N);
    for (int i = 0; i < N; i++) cout << ds[i];
}

} // namespace Bai5_Class

// ============================================================================
// PHỤ LỤC: ĐỌC / GHI FILE (Nếu đề yêu cầu đọc từ DATA.in / SV.in)
// ============================================================================
namespace File_IO {

void docFileMau() {
    ifstream fin("DATA.in");
    if (!fin.is_open()) return;
    string line;
    while (getline(fin, line)) {
        // Xử lý từng dòng
    }
    fin.close();
}

} // namespace File_IO

// ============================================================================
// MAIN MẪU: Khi đi thi, chỉ cần copy Phần cần dùng và mở comment phần main
// ============================================================================
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    // Ví dụ gọi thử:
    // Bai1_Ham::runTemplate();
    // Bai4_Struct::mainMau();
    // Bai5_Class::mainMau();

    return 0;
}
