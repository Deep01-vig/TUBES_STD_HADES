
#ifndef BOONSYSTEM_H_INCLUDED
#define BOONSYSTEM_H_INCLUDED

#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

// ==========================================
// 1. ADT NON-LINEAR: BINARY SEARCH TREE
// ==========================================
struct Skill {
    int idSkill;
    string namaSkill;
    string dewa;
    string deskripsi;
    int tier;
    bool unlocked;
};

typedef Skill infotypeSkill;
typedef struct elmSkill *adrSkill;

struct elmSkill {
    infotypeSkill info;
    adrSkill left;
    adrSkill right;
};

// Primitif BST
void createTree(adrSkill &root);
adrSkill createNodeSkill(int id, string nama, string dewa,
                         string deskripsi, int tier, bool unlocked);
void insertSkill(adrSkill &root, adrSkill p);
adrSkill searchSkill(adrSkill root, int id);

void buildAthenaTree(adrSkill &root);
void buildAresTree(adrSkill &root);
void buildZeusTree(adrSkill &root);
void buildDionysusTree(adrSkill &root);

void resetTree(adrSkill &root);

void printDaftarSkill(adrSkill root, int &nomor);

void collectLockedCandidates(adrSkill root, adrSkill parent,
                             adrSkill arr[], int &count);
int countTotalSkill(adrSkill root);
int countUnlockedSkill(adrSkill root);

// ==========================================
// 2. ADT LINEAR: SINGLY LINKED LIST INVENTORY
// ==========================================
struct elmInventory;
typedef elmInventory *adrInventory;

struct elmInventory {
    infotypeSkill info;
    adrInventory next;
};

struct ListInventory {
    adrInventory first;
    adrInventory last;
};

void createInventory(ListInventory &L);
bool isEmptyInventory(ListInventory L);
adrInventory createElmInventory(infotypeSkill x);
void insertLastInventory(ListInventory &L, adrInventory p);
bool searchInventory(ListInventory L, int id);
void printInventory(ListInventory L);

// Function delete baru
int deleteInventory(ListInventory &L, int nomor);

void clearInventory(ListInventory &L);

// ==========================================
// 3. ARRAY UNTUK MENAMPUNG OFFER GACHA
// ==========================================
struct OfferList {
    infotypeSkill data[3];
    int jumlah;
};

void generateGachaOffers(adrSkill rootAthena, adrSkill rootAres,
                         adrSkill rootZeus, adrSkill rootDionysus,
                         OfferList &offers);
void printGachaOffers(OfferList offers);

#endif // BOONSYSTEM_H_INCLUDED
