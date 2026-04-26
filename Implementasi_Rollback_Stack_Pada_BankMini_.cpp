#include <iostream>
#include <stack>
#include <vector>
#include <sstream>
#include <string>

struct Transaksi {
    std::string jenis;
    int jumlah;
    std::string asal;
    std::string tujuan;
};

std::string intToString(int angka) {
    std::stringstream ss;
    ss << angka;
    return ss.str();
}

class BankMini {
private:
    std::string username;
    std::string password;
    int saldo;
    std::stack<Transaksi> stackTransaksi;
    std::vector<std::string> riwayat;

public:
    BankMini(std::string user, std::string pass, int s)
        : username(user), password(pass), saldo(s) {}

    std::string getUsername() const {
        return username;
    }

    int getSaldo() const {
        return saldo;
    }

    bool cekLogin(const std::string& u, const std::string& p) const {
        return (u == username && p == password);
    }

    void cekSaldo() const {
        std::cout << "Saldo: Rp " << saldo << std::endl;
    }

    void tambahSaldo(int jumlah) {
        saldo += jumlah;
    }

    void kurangSaldo(int jumlah) {
        saldo -= jumlah;
    }

    void setor(BankMini &tujuan, int jumlah) {
        if (jumlah <= 0 || jumlah > saldo) {
            std::cout << "Input tidak valid / saldo tidak cukup\n";
            return;
        }

        kurangSaldo(jumlah);
        tujuan.tambahSaldo(jumlah);

        stackTransaksi.push({"setor", jumlah, username, tujuan.getUsername()});
        riwayat.push_back("Setor Rp " + intToString(jumlah) + " ke " + tujuan.getUsername());

        std::cout << "Setor berhasil\n";
    }

    void tarik(int jumlah) {
        if (jumlah <= 0 || jumlah > saldo) {
            std::cout << "Saldo tidak cukup / input salah\n";
            return;
        }

        kurangSaldo(jumlah);
        stackTransaksi.push({"tarik", jumlah, username, "-"});
        riwayat.push_back("Tarik Rp " + intToString(jumlah));

        std::cout << "Tarik berhasil\n";
    }

    void transfer(BankMini &tujuan, int jumlah) {
        if (jumlah <= 0 || jumlah > saldo) {
            std::cout << "Transfer gagal\n";
            return;
        }

        kurangSaldo(jumlah);
        tujuan.tambahSaldo(jumlah);

        stackTransaksi.push({"transfer", jumlah, username, tujuan.getUsername()});
        riwayat.push_back("Transfer Rp " + intToString(jumlah) + " ke " + tujuan.getUsername());

        std::cout << "Transfer berhasil\n";
    }

    void rollback(std::vector<BankMini> &akun) {
        if (stackTransaksi.empty()) {
            std::cout << "Tidak ada transaksi\n";
            return;
        }

        Transaksi t = stackTransaksi.top();
        stackTransaksi.pop();

        int idxTujuan = -1;
        for (std::size_t i = 0; i < akun.size(); i++) {
            if (akun[i].getUsername() == t.tujuan) {
                idxTujuan = i;
                break;
            }
        }

        if (t.jenis == "setor") {
            if (idxTujuan != -1) {
                tambahSaldo(t.jumlah); 
                akun[idxTujuan].kurangSaldo(t.jumlah);
            }
        }
        else if (t.jenis == "tarik") {
            tambahSaldo(t.jumlah);
        }
        else if (t.jenis == "transfer") {
            if (idxTujuan != -1) {
                tambahSaldo(t.jumlah);
                akun[idxTujuan].kurangSaldo(t.jumlah);
            }
        }

        riwayat.push_back("Rollback");
        std::cout << "Transaksi terakhir dibatalkan\n";
    }

    void riwayatTransaksi() const {
        std::cout << "\nRiwayat:\n";
        if (riwayat.empty()) {
            std::cout << "Kosong\n";
        } else {
            for (std::size_t i = 0; i < riwayat.size(); ++i) {
                std::cout << i + 1 << ". " << riwayat[i] << std::endl;
            }
        }
    }
};

void menu() {
    std::cout << "\n=== BANK MINI (SISTEM STACK - LIFO) ===\n";
    std::cout << "1. Cek Saldo\n";
    std::cout << "2. Setor\n";
    std::cout << "3. Tarik\n";
    std::cout << "4. Transfer\n";
    std::cout << "5. Riwayat\n";
    std::cout << "6. Rollback\n";
    std::cout << "7. Keluar\n";
}

int main() {

    std::vector<BankMini> akun = {
        BankMini("Alldi", "800880", 1000000),
        BankMini("Rizqi", "181522", 5000000),
        BankMini("Tidi", "123456", 7500000),
        BankMini("Iksan", "111222", 6000000),
        BankMini("JovanJalat", "999888", 9000000)
    };

    std::string user, pass;
    int indexAktif = -1;

    std::cout << "=== LOGIN BANK MINI (LIFO) ===\n";
    std::cout << "Username: "; std::cin >> user;
    std::cout << "Password: "; std::cin >> pass;

    for (std::size_t i = 0; i < akun.size(); ++i) {
        if (akun[i].cekLogin(user, pass)) {
            indexAktif = static_cast<int>(i);
            break;
        }
    }

    if (indexAktif == -1) {
        std::cout << "Login gagal\n";
        return 0;
    }

    std::cout << "Login berhasil\n";

    int pilih, jumlah;

    do {
        menu();
        std::cout << "Pilih: ";
        std::cin >> pilih;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(1000, '\n');
            std::cout << "Input harus angka\n";
            continue;
        }

        switch (pilih) {
            case 1:
                akun[indexAktif].cekSaldo();
                break;

            case 2: {
                std::cout << "\nDaftar akun:\n";
                for (std::size_t i = 0; i < akun.size(); ++i) {
                    std::cout << i << ". " << akun[i].getUsername() << std::endl;
                }

                int tujuanIndex;
                std::cout << "Setor ke (index): ";
                std::cin >> tujuanIndex;

                if (tujuanIndex < 0 || tujuanIndex >= akun.size()) {
                    std::cout << "Tujuan tidak valid\n";
                } else {
                    std::cout << "Jumlah setor: ";
                    std::cin >> jumlah;
                    akun[indexAktif].setor(akun[tujuanIndex], jumlah);
                }
                break;
            }

            case 3:
                std::cout << "Jumlah tarik: ";
                std::cin >> jumlah;
                akun[indexAktif].tarik(jumlah);
                break;

            case 4: {
                std::cout << "\nDaftar akun:\n";
                for (std::size_t i = 0; i < akun.size(); ++i) {
                    std::cout << i << ". " << akun[i].getUsername() << std::endl;
                }

                int tujuanIndex;
                std::cout << "Transfer ke (index): ";
                std::cin >> tujuanIndex;

                if (tujuanIndex < 0 || tujuanIndex >= akun.size() || tujuanIndex == indexAktif) {
                    std::cout << "Tujuan tidak valid\n";
                } else {
                    std::cout << "Jumlah transfer: ";
                    std::cin >> jumlah;
                    akun[indexAktif].transfer(akun[tujuanIndex], jumlah);
                }
                break;
            }

            case 5:
                akun[indexAktif].riwayatTransaksi();
                break;

            case 6:
                akun[indexAktif].rollback(akun);
                break;

            case 7:
                std::cout << "Keluar\n";
                break;

            default:
                std::cout << "Pilihan salah\n";
        }

    } while (pilih != 7);

    return 0;
}