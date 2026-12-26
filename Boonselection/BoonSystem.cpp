#include "BoonSystem.h"


// BINARY SEARCH TREE (SKILL TREE DEWA)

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

void resetTree(adrSkill &root) {
    if (root != nullptr) {
        resetTree(root->left);
        resetTree(root->right);
        delete root;
        root = nullptr;
    }
}

// ==========================================
// SKILL TREE ATHENA (ID: 1 - 7, Root: 4)
// ==========================================


// ==========================================
// MEMBANGUN SKILL TREE ARES (ID: 8 - 14, Root: 11)
// ==========================================


// ==========================================
// MEMBANGUN SKILL TREE ZEUS (ID: 15 - 21, Root: 18)
// ==========================================


// ==========================================
// MEMBANGUN SKILL TREE DIONYSUS (ID: 22 - 28, Root: 25)
// ==========================================


// ===================================
// HELPER LOGIKA PROGRESI TIER & GACHA
// ===================================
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

// =====================
// GENERATE GACHA OFFERS
// =====================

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
// IMPLEMENTASI SLL INVENTORY
// ==========================================

void createInventory(ListInventory &L) {
    L.first = nullptr;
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
    if (isEmptyInventory(L)) {
        L.first = p;
    } else {
        adrInventory q = L.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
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

    delete p;
    return id;
}

// ==========================================
// Print
// ==========================================
