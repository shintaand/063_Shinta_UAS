#include <iostream>
#include <fstream>

using namespace std;

struct skilltrainee {
    char namaskill[30];
    int nilai;
    skilltrainee* left;
    skilltrainee* right;

    skilltrainee(string nama, int n) {
        size_t i = 0;
        for (; i < nama.length() && i < 29; i++) namaskill[i] = nama[i];
        namaskill[i] = '\0';
        nilai = n;
        left = nullptr;
        right = nullptr;
    }
};

struct traineenode {
    int id;
    string nama;
    int umur;
    
    float vokal;       
    int totalinputvokal; 
 
    float dance;       
    int totalinputdance; 
    
    skilltrainee* skilltree; 
    traineenode* next;

    traineenode(int i, string n, int u, float v, float d) {
        id = i;
        nama = n;
        umur = u;
        vokal = v;
        totalinputvokal = 1; 
        dance = d;
        totalinputdance = 1; 
        
        skilltree = new skilltrainee("Vokal", (int)(v + 0.5));
        skilltree->left = new skilltrainee("Dance", (int)(d + 0.5));
        next = nullptr;
    }
};

traineenode* headtrainee = nullptr;

struct relasi {
    int idtujuan;
    string tiperelasi; 
    relasi* next;
    relasi(int id, string tipe) {
        idtujuan = id;
        tiperelasi = tipe;
        next = nullptr;
    }
};

struct grafrelasi {
    relasi* headlist[1000];

    grafrelasi() {
        for(int i = 0; i < 1000; i++) headlist[i] = nullptr;
    }

    void tambahrelasi(int id1, int id2, string tipe) {
        relasi* newrelasi1 = new relasi(id2, tipe);
        newrelasi1->next = headlist[id1];
        headlist[id1] = newrelasi1;

        relasi* newrelasi2 = new relasi(id1, tipe);
        newrelasi2->next = headlist[id2];
        headlist[id2] = newrelasi2;
    }

    void simpanrelasi() {
        ofstream file("database_relasi.csv");
        if (!file.is_open()) return;

        file << "ID1,ID2,tiperelasi\n";
        for (int i = 0; i < 1000; i++) {
            relasi* temp = headlist[i];
            while (temp != nullptr) {
                if (i < temp->idtujuan) {
                    file << i << "," << temp->idtujuan << "," << temp->tiperelasi << "\n";
                }
                temp = temp->next;
            }
        }
        file.close();
    }

    void bacarelasi() {
        ifstream file("database_relasi.csv");
        if (!file.is_open()) return;

        string line;
        getline(file, line); 

        while (getline(file, line)) {
            if (line.empty()) continue;

            string id1Str = "", id2Str = "", tipe = "";
            int kolom = 0;

            for (size_t i = 0; i < line.length(); i++) {
                if (line[i] == '\r' || line[i] == '\n') continue;
                if (line[i] == ',') {
                    kolom++;
                    continue;
                }
                if (kolom == 0) id1Str += line[i];
                else if (kolom == 1) id2Str += line[i];
                else if (kolom == 2) tipe += line[i];
            }

            int id1 = 0, id2 = 0;
            for(size_t i=0; i<id1Str.length(); i++) id1 = id1 * 10 + (id1Str[i] - '0');
            for(size_t i=0; i<id2Str.length(); i++) id2 = id2 * 10 + (id2Str[i] - '0');

            if (id1Str != "" && id2Str != "") {
                tambahrelasi(id1, id2, tipe);
            }
        }
        file.close();
    }

    void tampilkanrelasi(int id) {
        relasi* temp = headlist[id];
        if (temp == nullptr) {
            cout << "[ Belum dipasangkan dengan member lain ]\n";
            return;
        }
        while (temp != nullptr) {
            string namatujuan = "[ Tidak Diketahui ]";
            traineenode* t = headtrainee;
            while(t != nullptr) {
                if(t->id == temp->idtujuan) { namatujuan = t->nama; break; }
                t = t->next;
            }
            cout << namatujuan << " -> " << temp->tiperelasi << "\n";
            temp = temp->next;
        }
    }
} grafdebut;

const int MAX_TRAINEE = 30;
int hashkeys[MAX_TRAINEE];       
string hashvalues[MAX_TRAINEE];  

void inserthash(int id, string status) {
    int indeks = id % MAX_TRAINEE;
    while (hashkeys[indeks] != 0 && hashkeys[indeks] != id) {
        indeks = (indeks + 1) % MAX_TRAINEE; 
    }
    hashkeys[indeks] = id;
    hashvalues[indeks] = status;
}

string carihash(int id) {
    int indeks = id % MAX_TRAINEE;
    int awal = indeks;
    while (hashkeys[indeks] != 0) {
        if (hashkeys[indeks] == id) return hashvalues[indeks];
        indeks = (indeks + 1) % MAX_TRAINEE;
        if (indeks == awal) break;
    }
    return "Trainee"; 
}

struct stackdebut {
    traineenode* top;
    
    stackdebut() { top = nullptr; }

    void push(traineenode* trainee) {
        traineenode* newNode = new traineenode(trainee->id, trainee->nama, trainee->umur, trainee->vokal, trainee->dance);
        newNode->next = top;
        top = newNode;
        
        inserthash(trainee->id, "Debut");
    }

    void pop() {
        if (top == nullptr) return;
        traineenode* temp = top;
        
        inserthash(top->id, "Trainee");
        
        top = top->next;
        delete temp;
    }
} grupdebutsementara;

struct evaluasi {
    traineenode* front;
    traineenode* rear;
    
    evaluasi() { front = rear = nullptr; }

    void enqueue(traineenode* trainee) {
        traineenode* newNode = new traineenode(trainee->id, trainee->nama, trainee->umur, trainee->vokal, trainee->dance);
        newNode->totalinputvokal = trainee->totalinputvokal;
        newNode->totalinputdance = trainee->totalinputdance;
        if (rear == nullptr) {
            front = rear = newNode;
            return;
        }
        rear->next = newNode;
        rear = newNode;
    }

    void dequeue() {
        if (front == nullptr) return;
        traineenode* temp = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        delete temp;
    }
} antreanevaluasi;

int stringtoint(string s) {
    int hasil = 0;
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] >= '0' && s[i] <= '9') {
            hasil = hasil * 10 + (s[i] - '0');
        }
    }
    return hasil;
}

float stringtofloat(string s) {
    float hasil = 0.0f;
    float faktor = 1.0f;
    bool titikketemu = false;
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] == '.' || s[i] == ',') {
            titikketemu = true;
            continue;
        }
        if (s[i] >= '0' && s[i] <= '9') {
            if (!titikketemu) {
                hasil = hasil * 10.0f + (s[i] - '0');
            } else {
                faktor *= 0.1f;
                hasil += (s[i] - '0') * faktor;
            }
        }
    }
    return hasil;
}

void floattodesimal(float nilai) {
    int bulat = (int)nilai;
    int desimal = (int)((nilai - bulat) * 10 + 0.5f);
    if (desimal >= 10) {
        bulat += 1;
        desimal = 0;
    }
    cout << bulat << "." << desimal;
}

void simpandata() {
    ofstream file("database_trainee.csv");
    if (!file.is_open()) {
        cout << "[ Gagal sinkronisasi ke file CSV ]\n";
        return;
    }

    file << "ID,Nama,Umur,Vokal,Dance,Status\n";

    traineenode* temp = headtrainee;
    while (temp != nullptr) {
        string statusSekarang = carihash(temp->id);
        file << temp->id << "," << temp->nama << "," << temp->umur << "," 
             << temp->vokal << "," << temp->dance << "," << statusSekarang << "\n";
        temp = temp->next;
    }
    file.close();
}

void bacadata() {
    ifstream file("database_trainee.csv");
    if (!file.is_open()) return; 

    string line;
    getline(file, line); 

    while (getline(file, line)) {
        if(line.empty()) continue;
        
        string idStr = "", nama = "", umurStr = "", vokalStr = "", danceStr = "", statusStr = "";
        int kolom = 0;

        for (size_t i = 0; i < line.length(); i++) {
            if (line[i] == '\r' || line[i] == '\n') continue;
            if (line[i] == ',') {
                kolom++;
                continue;
            }
            if (kolom == 0) idStr += line[i];
            else if (kolom == 1) nama += line[i];
            else if (kolom == 2) umurStr += line[i];
            else if (kolom == 3) vokalStr += line[i];
            else if (kolom == 4) danceStr += line[i];
            else if (kolom == 5) statusStr += line[i];
        }

        int id = stringtoint(idStr);
        int umur = stringtoint(umurStr);
        float vokal = stringtofloat(vokalStr);
        float dance = stringtofloat(danceStr);

        if(statusStr == "") statusStr = "Trainee";

        traineenode* newTrainee = new traineenode(id, nama, umur, vokal, dance);
        if (headtrainee == nullptr) {
            headtrainee = newTrainee;
        } else {
            traineenode* temp = headtrainee;
            while (temp->next != nullptr) temp = temp->next;
            temp->next = newTrainee;
        }
        
        inserthash(id, statusStr);
        
        if(statusStr == "Debut") {
            grupdebutsementara.push(newTrainee);
        }
    }
    file.close();
}

void tampilkanranking() {
    if (headtrainee == nullptr) {
        cout << "[ Belum ada data ]\n";
        return;
    }

    int n = 0;
    traineenode* temp = headtrainee;
    while (temp != nullptr) { n++; temp = temp->next; }

    string nama[30];
    int skor[30];

    temp = headtrainee;
    for (int i = 0; i < n && i < 30; i++) {
        nama[i] = temp->nama;
        skor[i] = (int)(temp->vokal + temp->dance); 
        temp = temp->next;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (skor[j] < skor[j + 1]) {
                swap(skor[j], skor[j + 1]);
                swap(nama[j], nama[j + 1]);
            }
        }
    }

    cout << "\n------- PERINGKAT NILAI MEMBER -------\n";
    for (int i = 0; i < n; i++) {
        cout << i + 1 << ". " << nama[i] << " (Total Skor Nilai: " << skor[i] << ")\n";
    }
}

void keloladraft() {
    char pilihan;

    do {
        cout << "\n------- DRAFT GRUP DEBUT -------\n";
        
        if (grupdebutsementara.top == nullptr) {
            cout << " [ Draft Masih Kosong ]\n";
        } else {
            traineenode* temp = grupdebutsementara.top;
            int nomor = 1;
            while (temp != nullptr) {
                cout << " " << nomor++ << ". " << temp->nama << " (ID: " << temp->id << ") -> Status: " << carihash(temp->id) << "\n";
                temp = temp->next;
            }
        }
        
        cout << " [C] Cancel Trainee Terakhir\n";
        cout << " [E] Exit Kembali ke Menu Staff\n";
        cout << " Pilihan Anda: ";
        cin >> pilihan;
        cin.ignore();
        if (pilihan >= 'a' && pilihan <= 'z') pilihan -= 32; 

        if (pilihan == 'C') {
            if (grupdebutsementara.top != nullptr) {
                cout << "[  Dikeluarkan dari draft: " << grupdebutsementara.top->nama << " ]\n";
                grupdebutsementara.pop();
                simpandata();
            } else {
                cout << "[ Draft sudah kosong ]\n";
            }
        }
    } while (pilihan != 'E');
}

void tambahrelasigraf() {
    int id1, id2;
    string tipe;
    cout << "\n------- HUBUNGKAN RELASI MEMBER -------\n";
    cout << "Masukkan ID Trainee 1 : "; cin >> id1;
    cout << "Masukkan ID Trainee 2 : "; cin >> id2;
    cin.ignore();
    cout << "Jenis Relasi: ";
    getline(cin, tipe);

    bool t1 = false, t2 = false;
    traineenode* curr = headtrainee;
    while(curr != nullptr) {
        if(curr->id == id1) t1 = true;
        if(curr->id == id2) t2 = true;
        curr = curr->next;
    }

    if(t1 && t2) {
        grafdebut.tambahrelasi(id1, id2, tipe);
        cout << "[ Hubungan relasi antar member berhasil disimpan! ]\n";
        grafdebut.simpanrelasi();
    } else {
        cout << "[ ID Member tidak valid atau tidak ditemukan di database! ]\n";
    }
    cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
}

void tampilkansemuatrainee() {
    if (headtrainee == nullptr) {
        cout << "\n------- ALL MEMBER -------\n";
        cout << " [ Database Masih Kosong ]\n";
        return;
    }

    traineenode* temp = headtrainee;
    cout << "\n------- ALL MEMBER -------\n";

    while (temp != nullptr) {
        cout << "\nNama   : " << temp->nama;
        cout << "\nID     : " << temp->id;
        cout << "\nUmur   : " << temp->umur << " Tahun";
        cout << "\nStatus : " << carihash(temp->id); 
        cout << "\nNilai Vokal: "; floattodesimal(temp->vokal);
        cout << "\nNilai Dance: "; floattodesimal(temp->dance); 
        
        cout << "\nHubungan Kecocokan Grup:\n";
        grafdebut.tampilkanrelasi(temp->id);
        
        temp = temp->next; 
    }
}

void updateskilltree(skilltrainee* root, string namaskill, int nilaibaru) {
    if (root == nullptr) return;
    if (root->namaskill == namaskill) {
        root->nilai = nilaibaru;
        return;
    }
    updateskilltree(root->left, namaskill, nilaibaru);
    updateskilltree(root->right, namaskill, nilaibaru);
}

void inputnilai(traineenode* t) {
    float nilaivokal, nilaidance;
    cout << "\n==== INPUT RATING BARU UNTUK " << t->nama << " ====\n";
    cout << "Masukkan Nilai Vokal Baru (1-100): "; cin >> nilaivokal;
    cout << "Masukkan Nilai Dance Baru (1-100): "; cin >> nilaidance;
    cin.ignore();

    if(nilaivokal < 1 || nilaivokal > 100 || nilaidance < 1 || nilaidance > 100) {
        cout << "[ERROR] Nilai tidak valid!\n";
        return;
    }

    float totalvokal = (t->vokal * t->totalinputvokal) + nilaivokal;
    t->totalinputvokal++;
    t->vokal = totalvokal / t->totalinputvokal;

    float totaldance = (t->dance * t->totalinputdance) + nilaidance;
    t->totalinputdance++;
    t->dance = totaldance / t->totalinputdance;

    updateskilltree(t->skilltree, "Vokal", (int)(t->vokal + 0.5));
    updateskilltree(t->skilltree, "Dance", (int)(t->dance + 0.5));

    cout << "[Nilai sudah diperbaharui!]\n";
    cout << "Nilai Vokal Baru : "; floattodesimal(t->vokal); cout << "\n";
    cout << "Nilai Dance Baru : "; floattodesimal(t->dance); cout << "\n";
    
    simpandata(); 
}

void menustaff() {
    int pilihanstaff;
    string inputnama;

    do {
        cout << "\n------- STAFF ONLY -------\n";
        cout << "1. Daftarkan Trainee Baru\n";
        cout << "2. Masukkan Trainee ke Antrean Debut\n";
        cout << "3. Eksekusi Antrean Debut\n";
        cout << "4. Draft Debut Idol\n";
        cout << "5. Pasangkan Relasi Member\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "Pilih: ";
        cin >> pilihanstaff;
        cin.ignore();

        switch (pilihanstaff) {
            case 1: {
                int id, umur, vokal, dance;
                cout << "Masukkan ID (3 Angka) : "; cin >> id; cin.ignore();
                cout << "Masukkan Nama         : "; getline(cin, inputnama);

                bool namasudahada = false;
                traineenode* ceknama = headtrainee;
                while (ceknama != nullptr) {
                    if (ceknama->nama == inputnama) { namasudahada = true; break; }
                    ceknama = ceknama->next;
                }

                if (namasudahada) {
                    cout << "[ Trainee sudah ada ]\n";
                    break;
                }

                cout << "Masukkan Umur         : "; cin >> umur;
                cout << "Nilai Vokal (1-100)   : "; cin >> vokal;
                cout << "Nilai Dance (1-100)   : "; cin >> dance; cin.ignore();
                
                int idawal = id; 
                bool idsudahada;
                do {
                    idsudahada = false;
                    traineenode* cekid = headtrainee;
                    while (cekid != nullptr) {
                        if (cekid->id == id) { idsudahada = true; id++; break; }
                        cekid = cekid->next;
                    }
                } while (idsudahada);

                if (id != idawal) {
                    cout << "[ID otomatis dialihkan ke ID: " << id << "]\n";
                }
                
                traineenode* newTrainee = new traineenode(id, inputnama, umur, (float)vokal, (float)dance);
                if (headtrainee == nullptr) {
                    headtrainee = newTrainee;
                } else {
                    traineenode* temp = headtrainee;
                    while (temp->next != nullptr) temp = temp->next;
                    temp->next = newTrainee;
                }
                
                inserthash(id, "Trainee");
                simpandata(); 
                cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
                break;
            }
            case 2: {
                traineenode* curr = headtrainee;
                int count = 0;
                while (curr != nullptr) {
                    if (carihash(curr->id) != "Debut") {
                        antreanevaluasi.enqueue(curr);
                        count++;
                    }
                    curr = curr->next;
                }
                cout << "[ " << count << " Trainee aktif masuk ke antrean ]\n";
                cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
                break;
            }
            case 3:
                if (antreanevaluasi.front != nullptr) {
                    traineenode* traineeSelesai = antreanevaluasi.front;
                    cout << "[ Evaluasi " << traineeSelesai->nama << " selesai dinilai ]\n";
                    
                    traineenode* temp = headtrainee;
                    bool ditemukan = false;
                    while (temp != nullptr) {
                        if (temp->id == traineeSelesai->id) {
                            grupdebutsementara.push(temp); 
                            ditemukan = true;
                            break;
                        }
                        temp = temp->next;
                    }
                    
                    antreanevaluasi.dequeue(); 
                    
                    if (ditemukan) {
                        simpandata(); 
                    }
                } else {
                    cout << "[ Antrean evaluasi kosong ]\n";
                }
                cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
                break;
            case 4:
                keloladraft();
                break;
            case 5:
                tambahrelasigraf();
                break;
            case 0:
                return;
            default:
                cout << "Pilihan tidak tersedia.\n";
        }
    } while (pilihanstaff != 0);
}

int main() {
    for (int i = 0; i < MAX_TRAINEE; i++) hashkeys[i] = 0;

    bacadata();
    grafdebut.bacarelasi();

    int pilihan;
    string inputnama;

    do {
        cout << "\n------- IDOL TRAINEE EVALUATOR -------\n";
        cout << "1. Cari Member (Nama / ID)\n";
        cout << "2. Tampilkan Semua Member\n";
        cout << "3. Tampilkan Peringkat Nilai Member\n";
        cout << "4. Beri Nilai Untuk Member\n";
        cout << "5. Cek Status Kontrak Member\n";
        cout << "9. Keluar Aplikasi\n";
        cout << "Pilih Menu: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1: {
                cout << "Masukkan Nama atau ID Member yang dicari: "; 
                getline(cin, inputnama);
                
                traineenode* temp = headtrainee;
                bool ketemu = false;

                bool inputangka = !inputnama.empty();
                for (size_t i = 0; i < inputnama.length(); i++) {
                    if (inputnama[i] < '0' || inputnama[i] > '9') { inputangka = false; break; }
                }

                int cariid = inputangka ? stringtoint(inputnama) : -1;

                while (temp != nullptr) {
                    if ((inputangka && temp->id == cariid) || (!inputangka && temp->nama == inputnama)) {
                        cout << "\nNama: " << temp->nama << " (ID: " << temp->id << ")\n";
                        cout << "Umur: " << temp->umur << " tahun\n";
                        cout << "Status: " << carihash(temp->id); 
                        cout << "\nNilai Vokal: "; floattodesimal(temp->vokal); 
                        cout << "\nNilai Dance: "; floattodesimal(temp->dance); cout << "\n";
                        cout << "Relasi dengan Member Lain:\n";
                        grafdebut.tampilkanrelasi(temp->id);
                        ketemu = true;
                        break;
                    }
                    temp = temp->next;
                }
                if (!ketemu) cout << "[ Member tidak ditemukan ]\n";
                cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
                break;
            }
            case 2:
                tampilkansemuatrainee();
                cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
                break;
            case 3:
                tampilkanranking();
                cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
                break;
            case 4: {
                cout << "Masukkan Nama atau ID Member yang akan diberi nilai: ";
                getline(cin, inputnama);
                
                traineenode* temp = headtrainee;
                bool ketemu = false;

                bool inputangka = !inputnama.empty();
                for (size_t i = 0; i < inputnama.length(); i++) {
                    if (inputnama[i] < '0' || inputnama[i] > '9') { inputangka = false; break; }
                }
                int cariid = inputangka ? stringtoint(inputnama) : -1;

                while (temp != nullptr) {
                    if ((inputangka && temp->id == cariid) || (!inputangka && temp->nama == inputnama)) {
                        inputnilai(temp);
                        ketemu = true;
                        break;
                    }
                    temp = temp->next;
                }
                if (!ketemu) cout << "[ Member tidak ditemukan ]\n";
                cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
                break;
            }
            case 5: {
                int cariid;
                cout << "Masukkan ID Member: "; cin >> cariid; cin.ignore();
                traineenode* temp = headtrainee;
                bool ditemukan = false;

                while (temp != nullptr) {
                    if (temp->id == cariid) {
                        cout << "Nama Member: " << temp->nama << "\n";
                        cout << "Status Kontrak: " << carihash(cariid) << "\n";
                        ditemukan = true;
                        break;
                    }
                    temp = temp->next;
                }

                if (!ditemukan) {
                    cout << "[ ID Member tidak terdaftar di database! ]\n";
                }

                cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
                break;
            }
            case 0: {
                string pass;
                cout << "Masukkan Password: ";
                getline(cin, pass);
                if (pass == "staff101") {
                    menustaff();
                } else {
                    cout << "Password Salah!\n";
                    cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
                }
                break;
            }
            case 9:
                break;
            default:
                cout << "Pilihan salah.\n";
                cout << "\nTekan Enter untuk melanjutkan..."; cin.get();
        }
    } while (pilihan != 9);

    return 0;
}