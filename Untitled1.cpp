#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Struktur data untuk mata kuliah
struct Course {
    string name;
    string lecturer;
};

// Data akan diisi secara dinamis melalui input user
vector<Course> courses;
vector<string> rooms;
vector<string> times;

// Menyimpan hasil jadwal
vector<int> assignedRoom;
vector<int> assignedTime;

// Fungsi untuk mengecek apakah penempatan valid (Constraint Checking)
bool isValid(int courseIndex, int roomIndex, int timeIndex) {
    for (int i = 0; i < courseIndex; i++) {
        // 1. Cek bentrok ruangan pada waktu yang sama
        if (assignedRoom[i] == roomIndex && assignedTime[i] == timeIndex) {
            return false;
        }

        // 2. Cek bentrok dosen pada waktu yang sama
        if (courses[i].lecturer == courses[courseIndex].lecturer &&
            assignedTime[i] == timeIndex) {
            return false;
        }
    }
    return true;
}

// Fungsi utama Backtracking
bool backtrack(int courseIndex) {
    // Base Case: Jika semua mata kuliah sudah dijadwalkan
    if (courseIndex == courses.size()) {
        return true;
    }

    // Coba semua kombinasi ruangan dan waktu
    for (size_t r = 0; r < rooms.size(); r++) {
        for (size_t t = 0; t < times.size(); t++) {
            if (isValid(courseIndex, r, t)) {
                // Lakukan Pilihan (State diubah)
                assignedRoom[courseIndex] = r;
                assignedTime[courseIndex] = t;

                // Rekursi maju ke mata kuliah berikutnya
                if (backtrack(courseIndex + 1)) {
                    return true;
                }

                // BACKTRACK: Jika gagal/buntu, batalkan pilihan (Reset State)
                assignedRoom[courseIndex] = -1;
                assignedTime[courseIndex] = -1;
            }
        }
    }

    // Tidak ada kombinasi yang valid dari titik ini
    return false;
}

// Fungsi menampilkan hasil jadwal ke layar
void printSchedule() {
    cout << "\n========================================" << endl;
    cout << "===== HASIL PENJADWALAN MATA KULIAH =====" << endl;
    cout << "========================================" << endl;
    for (size_t i = 0; i < courses.size(); i++) {
        cout << "Mata Kuliah : " << courses[i].name << endl;
        cout << "Dosen       : " << courses[i].lecturer << endl;
        cout << "Ruangan     : " << rooms[assignedRoom[i]] << endl;
        cout << "Waktu       : " << times[assignedTime[i]] << endl;
        cout << "----------------------------------------" << endl;
    }
}

int main() {
    int jumlahMatkul, jumlahRuangan, jumlahWaktu;

    cout << "========================================" << endl;
    cout << "   PROGRAM PENJADWALAN BACKTRACKING     " << endl;
    cout << "========================================" << endl;

    // 1. Input Data Mata Kuliah & Dosen
    cout << "Masukkan JUMLAH MATA KULIAH: "; 
    cin >> jumlahMatkul;
    cin.ignore(); // Membersihkan sisa tombol enter di buffer
    
    for (int i = 0; i < jumlahMatkul; i++) {
        Course c;
        cout << "\n-> Mata Kuliah ke-" << i + 1 << endl;
        cout << "   Nama Mata Kuliah : "; getline(cin, c.name);
        cout << "   Dosen Pengampu   : "; getline(cin, c.lecturer);
        courses.push_back(c);
    }

    // 2. Input Data Ruangan
    cout << "\n========================================" << endl;
    cout << "Masukkan JUMLAH RUANGAN: "; 
    cin >> jumlahRuangan;
    cin.ignore();
    
    for (int i = 0; i < jumlahRuangan; i++) {
        string r;
        cout << "   Nama Ruangan ke-" << i + 1 << " (Contoh: R1): "; 
        getline(cin, r);
        rooms.push_back(r);
    }

    // 3. Input Data Slot Waktu
    cout << "\n========================================" << endl;
    cout << "Masukkan JUMLAH SLOT WAKTU: "; 
    cin >> jumlahWaktu;
    cin.ignore();
    
    for (int i = 0; i < jumlahWaktu; i++) {
        string t;
        cout << "   Slot Waktu ke-" << i + 1 << " (Contoh: Senin 08.00-10.00): "; 
        getline(cin, t);
        times.push_back(t);
    }

    // Alokasikan memori vector hasil sesuai dengan jumlah inputan matkul
    assignedRoom.resize(courses.size(), -1);
    assignedTime.resize(courses.size(), -1);

    cout << "\n[Sistem]: Sedang mencari kombinasi jadwal terbaik..." << endl;

    // Jalankan algoritma backtracking dimulai dari indeks ke-0
    if (backtrack(0)) {
        printSchedule();
    } else {
        cout << "\n[Gagal]: Tidak ditemukan kombinasi jadwal yang valid. Terjadi bentrok absolut!" << endl;
    }

    return 0;
}

