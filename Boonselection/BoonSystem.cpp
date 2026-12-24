#include "BoonSystem.h"

// ==========================================
// IMPLEMENTASI BINARY SEARCH TREE (SKILL TREE DEWA)
// ==========================================
void createTree(adrSkill &root) {
    root = nullptr;
}

adrSkill createNodeSkill(int id, string nama, string dewa,
                         string deskripsi, int tier, bool unlocked) {
    adrSkill p = new elmSkill;
    p->info.idSkill = id;
    p->info.namaSkill = nama;
    p->info.dewa = dewa;
    p->info.deskripsi = deskripsi;
    p->info.tier = tier;
    p->info.unlocked = unlocked;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

void insertSkill(adrSkill &root, adrSkill p) {
    if (root == nullptr) {
        root = p;
    } else if (p->info.idSkill < root->info.idSkill) {
        insertSkill(root->left, p);
    } else if (p->info.idSkill > root->info.idSkill) {
        insertSkill(root->right, p);
    } else {
        delete p;
    }
}

adrSkill searchSkill(adrSkill root, int id) {
    if (root == nullptr) {
        return nullptr;
    } else if (id < root->info.idSkill) {
        return searchSkill(root->left, id);
    } else if (id > root->info.idSkill) {
        return searchSkill(root->right, id);
    } else {
        return root;
    }
}

// ==========================================
// SKILL TREE ATHENA (ID: 1 - 7, Root: 4)
// ==========================================
void buildAthenaTree(adrSkill &root) {
    createTree(root);

    insertSkill(root, createNodeSkill(4, "Divine Strike", "Athena",
        "Serangan menjadi lebih kuat dan dapat melakukan Deflect", 1, false));

    insertSkill(root, createNodeSkill(2, "Blinding Flash", "Athena",
        "Kemampuan Deflect juga memberikan efek Exposed kepada musuh", 2, false));

    insertSkill(root, createNodeSkill(6, "Brilliant Riposte", "Athena",
        "Serangan hasil Deflect memberikan damage lebih besar", 2, false));

    insertSkill(root, createNodeSkill(1, "Divine Protection", "Athena",
        "Memberikan pelindung yang dapat menahan serangan", 3, false));

    insertSkill(root, createNodeSkill(3, "Deathless Stand", "Athena",
        "Memperpanjang durasi kebal setelah menggunakan Death Defiance", 3, false));

    insertSkill(root, createNodeSkill(5, "Last Stand", "Athena",
        "Death Defiance memulihkan HP lebih banyak", 3, false));

    insertSkill(root, createNodeSkill(7, "Holy Shield", "Athena",
        "Setelah menerima damage, memberikan damage kepada musuh sekitar", 3, false));
}

// ==========================================
// MEMBANGUN SKILL TREE ARES (ID: 8 - 14, Root: 11)
// ==========================================
void buildAresTree(adrSkill &root) {
    createTree(root);

    insertSkill(root, createNodeSkill(11, "Curse of Agony", "Ares",
        "Serangan memberikan efek Doom kepada musuh", 1, false));

    insertSkill(root, createNodeSkill(9, "Dire Misfortune", "Ares",
        "Efek Doom memberikan damage tambahan ketika diterapkan berulang kali", 2, false));

    insertSkill(root, createNodeSkill(13, "Impending Doom", "Ares",
        "Efek Doom memberikan damage lebih besar tetapi membutuhkan waktu lebih lama", 2, false));

    insertSkill(root, createNodeSkill(8, "Curse of Pain", "Ares",
        "Serangan Special memberikan efek Doom kepada musuh", 3, false));

    insertSkill(root, createNodeSkill(10, "Battle Rage", "Ares",
        "Setelah mengalahkan musuh, serangan berikutnya memberikan damage lebih besar", 3, false));

    insertSkill(root, createNodeSkill(12, "Slicing Shot", "Ares",
        "Cast menghasilkan Blade Rift yang bergerak ke arah musuh", 3, false));

    insertSkill(root, createNodeSkill(14, "Blade Dash", "Ares",
        "Dash meninggalkan Blade Rift di posisi awal", 3, false));
}

// ==========================================
// MEMBANGUN SKILL TREE ZEUS (ID: 15 - 21, Root: 18)
// ==========================================
void buildZeusTree(adrSkill &root) {
    createTree(root);

    insertSkill(root, createNodeSkill(18, "Thunder Flourish", "Zeus",
        "Special memanggil petir yang menyerang musuh di sekitar", 1, false));

    insertSkill(root, createNodeSkill(16, "High Voltage", "Zeus",
        "Serangan petir memberikan damage dalam area yang lebih luas", 2, false));

    insertSkill(root, createNodeSkill(20, "Double Strike", "Zeus",
        "Serangan petir memiliki kemungkinan untuk menyerang dua kali", 2, false));

    insertSkill(root, createNodeSkill(15, "Static Discharge", "Zeus",
        "Efek petir memberikan status Jolted kepada musuh", 3, false));

    insertSkill(root, createNodeSkill(17, "Storm Lightning", "Zeus",
        "Serangan chain lightning dapat memantul lebih banyak", 3, false));

    insertSkill(root, createNodeSkill(19, "Splitting Bolt", "Zeus",
        "Serangan petir menghasilkan ledakan tambahan", 3, false));

    insertSkill(root, createNodeSkill(21, "Clouded Judgement", "Zeus",
        "God Gauge terisi lebih cepat ketika memberikan atau menerima damage", 3, false));
}

// ==========================================
// MEMBANGUN SKILL TREE DIONYSUS (ID: 22 - 28, Root: 25)
// ==========================================
void buildDionysusTree(adrSkill &root) {
    createTree(root);

    insertSkill(root, createNodeSkill(25, "Drunken Strike", "Dionysus",
        "Serangan memberikan efek Hangover kepada musuh", 1, false));

    insertSkill(root, createNodeSkill(23, "Drunken Flourish", "Dionysus",
        "Special memberikan efek Hangover kepada musuh", 2, false));

    insertSkill(root, createNodeSkill(27, "Drunken Dash", "Dionysus",
        "Dash memberikan efek Hangover kepada musuh di sekitar", 2, false));

    insertSkill(root, createNodeSkill(22, "Trippy Shot", "Dionysus",
        "Cast menghasilkan ledakan yang meninggalkan Festive Fog", 3, false));

    insertSkill(root, createNodeSkill(24, "Dionysus' Aid", "Dionysus",
        "Call memberikan efek Hangover kepada musuh di sekitar", 3, false));

    insertSkill(root, createNodeSkill(26, "After Party", "Dionysus",
        "Memulihkan HP jika HP berada di bawah batas tertentu setelah Encounter", 3, false));

    insertSkill(root, createNodeSkill(28, "Strong Drink", "Dionysus",
        "Fountain memulihkan seluruh HP dan memberikan bonus damage", 3, false));
}

// ==========================================
// RESET BINARY SEARCH TREE
// ==========================================
void resetTree(adrSkill &root) {
    if (root != nullptr) {
        resetTree(root->left);
        resetTree(root->right);
        delete root;
        root = nullptr;
    }
}

// ==========================================
// HELPER LOGIKA PROGRESI TIER & GACHA
// ==========================================
void collectLockedCandidates(adrSkill root, adrSkill parent,
                             adrSkill arr[], int &count) {
    if (root != nullptr) {
        if (!root->info.unlocked && (parent == nullptr || parent->info.unlocked)) {
            arr[count] = root;
            count++;
        }

        collectLockedCandidates(root->left, root, arr, count);
        collectLockedCandidates(root->right, root, arr, count);
    }
}

int countTotalSkill(adrSkill root) {
    if (root == nullptr) {
        return 0;
    }

    return 1 + countTotalSkill(root->left)
             + countTotalSkill(root->right);
}

int countUnlockedSkill(adrSkill root) {
    if (root == nullptr) {
        return 0;
    }

    int hitung;
    if (root->info.unlocked) {
        hitung = 1;
    } else {
        hitung = 0;
    }

    return hitung + countUnlockedSkill(root->left) + countUnlockedSkill(root->right);
}

// ==========================================
// IMPLEMENTASI SLL INVENTORY
// ==========================================
void createInventory(ListInventory &L) {
    L.first = nullptr;
    L.last = nullptr;
}

bool isEmptyInventory(ListInventory L) {
    return L.first == nullptr;
}

adrInventory createElmInventory(infotypeSkill x) {
    adrInventory p = new elmInventory;
    p->info = x;
    p->next = nullptr;
    return p;
}

void insertLastInventory(ListInventory &L, adrInventory p) {
    p->next = nullptr;

    if (isEmptyInventory(L)) {
        L.first = p;
        L.last = p;
    } else {
        L.last->next = p;
        L.last = p;
    }
}

bool searchInventory(ListInventory L, int id) {
    adrInventory p = L.first;

    while (p != nullptr) {
        if (p->info.idSkill == id) {
            return true;
        }

        p = p->next;
    }

    return false;
}

void printInventory(ListInventory L) {
    if (isEmptyInventory(L)) {
        cout << "Inventory masih kosong." << endl;
        return;
    }

    adrInventory p = L.first;
    int nomor = 1;

    while (p != nullptr) {
        cout << nomor << ". " << p->info.namaSkill
             << " [" << p->info.dewa
             << " - Tier " << p->info.tier << "]" << endl;

        cout << "   Efek: " << p->info.deskripsi << endl;

        p = p->next;
        nomor++;
    }
}

void clearInventory(ListInventory &L) {
    while (!isEmptyInventory(L)) {
        adrInventory p = L.first;
        L.first = L.first->next;
        delete p;
    }

    L.last = nullptr;
}

int deleteInventory(ListInventory &L, int nomor) {
    adrInventory p = L.first;
    adrInventory prev = nullptr;
    int posisi = 1;

    while (p != nullptr && posisi < nomor) {
        prev = p;
        p = p->next;
        posisi++;
    }

    if (p == nullptr) {
        return 0;
    }

    int id = p->info.idSkill;

    if (p == L.first) {
        L.first = p->next;
    } else {
        prev->next = p->next;
    }

    if (p == L.last) {
        L.last = prev;
    }

    delete p;

    if (L.first == nullptr) {
        L.last = nullptr;
    }

    return id;
}
// ==========================================
// GENERATE GACHA OFFERS MENGGUNAKAN ARRAY
// ==========================================
void generateGachaOffers(adrSkill rootAthena, adrSkill rootAres,
                         adrSkill rootZeus, adrSkill rootDionysus,
                         OfferList &offers) {
    adrSkill kandidat[30];
    int jumlahKandidat = 0;

    offers.jumlah = 0;

    collectLockedCandidates(rootAthena, nullptr,
                            kandidat, jumlahKandidat);
    collectLockedCandidates(rootAres, nullptr,
                            kandidat, jumlahKandidat);
    collectLockedCandidates(rootZeus, nullptr,
                            kandidat, jumlahKandidat);
    collectLockedCandidates(rootDionysus, nullptr,
                            kandidat, jumlahKandidat);

    if (jumlahKandidat == 0) {
        return;
    }

    // Fisher-Yates Shuffle
    for (int i = jumlahKandidat - 1; i > 0; i--) {
        int j = rand() % (i + 1);

        adrSkill temp = kandidat[i];
        kandidat[i] = kandidat[j];
        kandidat[j] = temp;
    }

    if (jumlahKandidat < 3) {
        offers.jumlah = jumlahKandidat;
    } else {
        offers.jumlah = 3;
    }

    for (int i = 0; i < offers.jumlah; i++) {
        offers.data[i] = kandidat[i]->info;
    }
}

// ==========================================
// MENAMPILKAN OFFER GACHA
// ==========================================
void printGachaOffers(OfferList offers) {
    for (int i = 0; i < offers.jumlah; i++) {
        cout << i + 1 << ". [" << offers.data[i].dewa
             << " - Tier " << offers.data[i].tier << "] "
             << offers.data[i].namaSkill << endl;

        cout << "   -> " << offers.data[i].deskripsi << endl;
    }
}

// ==========================================
// MENAMPILKAN DAFTAR BOON BERDASARKAN DEWA
// ==========================================
void printDaftarSkill(adrSkill root, int &nomor) {
    if (root != nullptr) {
        string status;
        if (root->info.unlocked) {
            status = "UNLOCKED";
        } else {
            status = "LOCKED";
        }

        cout << nomor << ". " << root->info.namaSkill << endl;
        cout << "   Tier   : " << root->info.tier << endl;
        cout << "   Status : " << status << endl;
        cout << "   Efek   : " << root->info.deskripsi << endl;
        cout << endl;

        nomor++;

        printDaftarSkill(root->left, nomor);
        printDaftarSkill(root->right, nomor);
    }
}
