#include "BoonSystem.h"


// IMPLEMENTASI BINARY SEARCH TREE (SKILL TREE DEWA)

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

// HELPER LOGIKA PROGRESI TIER & GACHA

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


// GENERATE GACHA OFFERS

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