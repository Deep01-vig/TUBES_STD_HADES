#include <iostream>
#include "BoonSystem.h"

using namespace std;

int main() {
    srand(time(0));

    adrSkill rootAthena;
    adrSkill rootAres;
    adrSkill rootZeus;
    adrSkill rootDionysus;

    ListInventory inventory;
    OfferList offers;

    string pilihan;
    int ruangan = 1;

    createInventory(inventory);

    buildAthenaTree(rootAthena);
    buildAresTree(rootAres);
    buildZeusTree(rootZeus);
    buildDionysusTree(rootDionysus);

    do {
        cout << "\n\n";
        cout << "============================================================" << endl;
        cout << "               SIMULASI ROGUELIKE BOON SYSTEM               " << endl;
        cout << "============================================================" << endl;
        cout << "1. Masuk Ruangan & Pilih Offer (Gacha Boon)" << endl;
        cout << "2. Lihat Skill Terpasang (Inventory)" << endl;
        cout << "3. Cek Pohon Skill Dewa (Upgrade Tree)" << endl;
        cout << "4. Reset Permainan (New Run)" << endl;
        cout << "0. Keluar" << endl;
        cout << "------------------------------------------------------------" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;
        cout << "\n\n";

        if (pilihan == "1") {
            cout << "\n--- MEMASUKI RUANGAN KE-" << ruangan << " ---" << endl;

            generateGachaOffers(
                rootAthena,
                rootAres,
                rootZeus,
                rootDionysus,
                offers
            );

            if (offers.jumlah == 0) {
                cout << "Selamat! Semua Boon Dewa sudah terbuka!" << endl;
            } else {
                cout << "Dewa menawarkan pilihan Boon berikut:" << endl;

                printGachaOffers(offers);

                cout << "0. Lewati (Skip Offer)" << endl;

                string pilihOffer;

                cout << "\nPilih Boon yang ingin diambil: ";
                cin >> pilihOffer;
                cout << "\n\n";

                int idxOffer = -1;
                if (pilihOffer == "1") {
                    idxOffer = 1;
                } else if (pilihOffer == "2") {
                    idxOffer = 2;
                } else if (pilihOffer == "3") {
                    idxOffer = 3;
                }

                if (idxOffer >= 1 && idxOffer <= offers.jumlah) {
                    infotypeSkill boon = offers.data[idxOffer - 1];
                    adrSkill target = nullptr;

                    // Mencari skill pada Tree sesuai dewanya
                    if (boon.dewa == "Athena") {
                        target = searchSkill(rootAthena, boon.idSkill);
                    } else if (boon.dewa == "Ares") {
                        target = searchSkill(rootAres, boon.idSkill);
                    } else if (boon.dewa == "Zeus") {
                        target = searchSkill(rootZeus, boon.idSkill);
                    } else if (boon.dewa == "Dionysus") {
                        target = searchSkill(rootDionysus, boon.idSkill);
                    }

                    if (target != nullptr &&
                        !target->info.unlocked &&
                        !searchInventory(inventory, boon.idSkill)) {

                        target->info.unlocked = true;

                        insertLastInventory(
                            inventory,
                            createElmInventory(target->info)
                        );

                        cout << "\n[BERHASIL] Kamu mendapatkan Boon: "
                             << target->info.namaSkill << "!" << endl;

                        cout << "Dewa: " << target->info.dewa << endl;
                        cout << "Tier: " << target->info.tier << endl;

                    } else {
                        cout << "Gagal mendapatkan Boon." << endl;
                    }

                } else if (pilihOffer == "0") {
                    cout << "Kamu melewati tawaran Boon di ruangan ini." << endl;

                } else {
                    cout << "Pilihan tidak tersedia!" << endl;
                }

                ruangan++;
            }

        } else if (pilihan == "2") {
            cout << "\n============================================================" << endl;
            cout << "                SKILL TERPASANG (INVENTORY)                 " << endl;
            cout << "============================================================\n" << endl;

            printInventory(inventory);

            int aktif = countUnlockedSkill(rootAthena) + countUnlockedSkill(rootAres)
                      + countUnlockedSkill(rootZeus) + countUnlockedSkill(rootDionysus);
            int total = countTotalSkill(rootAthena) + countTotalSkill(rootAres)
                      + countTotalSkill(rootZeus) + countTotalSkill(rootDionysus);

            cout << "\n------------------------------------------------------------" << endl;
            cout << "Total Skill Aktif: " << aktif << " / " << total << endl;
            cout << "------------------------------------------------------------" << endl;

            if (!isEmptyInventory(inventory)) {
                string pilihHapus;
                cout << "\nMasukkan nomor skill yang ingin dihapus (0 = kembali): ";
                cin >> pilihHapus;

                if (pilihHapus != "0") {
                    int nomor = atoi(pilihHapus.c_str());
                    int id = 0;

                    if (nomor > 0) {
                        id = deleteInventory(inventory, nomor);
                    }

                    if (id == 0) {
                        cout << "\nNomor tidak valid!" << endl;
                    } else {
                        adrSkill target = searchSkill(rootAthena, id);
                        if (target == nullptr) target = searchSkill(rootAres, id);
                        if (target == nullptr) target = searchSkill(rootZeus, id);
                        if (target == nullptr) target = searchSkill(rootDionysus, id);

                        if (target != nullptr) {
                            target->info.unlocked = false;
                            cout << "\n" << target->info.namaSkill << " berhasil dihapus." << endl;
                        }
                    }
                }
            }

        } else if (pilihan == "3") {
            string pilihDewa;

            do {
                cout << "\n\n";
                cout << "\n============================================================" << endl;
                cout << "                       POHON SKILL DEWA                     " << endl;
                cout << "============================================================" << endl;
                cout << "\nPilih Dewa:" << endl;
                cout << "1. Athena" << endl;
                cout << "2. Ares" << endl;
                cout << "3. Zeus" << endl;
                cout << "4. Dionysus" << endl;
                cout << "0. Kembali" << endl;
                cout << "------------------------------------------------------------" << endl;
                cout << "Pilih dewa: ";
                cin >> pilihDewa;
                cout << "\n\n";

                if (pilihDewa == "1") {
                    cout << "\n============================================================" << endl;
                    cout << "                       ATHENA BOONS                         " << endl;
                    cout << "============================================================" << endl;

                    int nomor = 1;
                    printDaftarSkill(rootAthena, nomor);

                    cout << "------------------------------------------------------------" << endl;
                    cout << "0. Kembali" << endl;

                    string kembali;
                    cout << "Pilih: ";
                    cin >> kembali;

                } else if (pilihDewa == "2") {
                    cout << "\n============================================================" << endl;
                    cout << "                        ARES BOONS                          " << endl;
                    cout << "============================================================" << endl;

                    int nomor = 1;
                    printDaftarSkill(rootAres, nomor);

                    cout << "------------------------------------------------------------" << endl;
                    cout << "0. Kembali" << endl;

                    string kembali;
                    cout << "Pilih: ";
                    cin >> kembali;

                } else if (pilihDewa == "3") {
                    cout << "\n============================================================" << endl;
                    cout << "                        ZEUS BOONS                          " << endl;
                    cout << "============================================================" << endl;

                    int nomor = 1;
                    printDaftarSkill(rootZeus, nomor);

                    cout << "------------------------------------------------------------" << endl;
                    cout << "0. Kembali" << endl;

                    string kembali;
                    cout << "Pilih: ";
                    cin >> kembali;

                } else if (pilihDewa == "4") {
                    cout << "\n============================================================" << endl;
                    cout << "                      DIONYSUS BOONS                        " << endl;
                    cout << "============================================================" << endl;

                    int nomor = 1;
                    printDaftarSkill(rootDionysus, nomor);

                    cout << "------------------------------------------------------------" << endl;
                    cout << "0. Kembali" << endl;

                    string kembali;
                    cout << "Pilih: ";
                    cin >> kembali;

                } else if (pilihDewa != "0") {
                    cout << "\nPilihan dewa tidak valid!" << endl;
                }

            } while (pilihDewa != "0");

        } else if (pilihan == "4") {
            resetTree(rootAthena);
            resetTree(rootAres);
            resetTree(rootZeus);
            resetTree(rootDionysus);

            clearInventory(inventory);

            buildAthenaTree(rootAthena);
            buildAresTree(rootAres);
            buildZeusTree(rootZeus);
            buildDionysusTree(rootDionysus);

            ruangan = 1;

            cout << "\n[RESET] Permainan diulang dari awal (New Run)." << endl;
            cout << "Semua skill kembali ke status awal!" << endl;

        } else if (pilihan == "0") {
            cout << "\nKeluar dari simulasi. Terima kasih!" << endl;

        } else {
            cout << "\nMenu tidak valid, silakan pilih 0 - 4." << endl;
        }

    } while (pilihan != "0");

    resetTree(rootAthena);
    resetTree(rootAres);
    resetTree(rootZeus);
    resetTree(rootDionysus);

    clearInventory(inventory);

    return 0;
}
