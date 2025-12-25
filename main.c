#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int type;            
    long harvest_time;    
    int is_occupied;
} Plot;

typedef struct {
    char name[50];
    int balance;
    int inv[3];           
    int land_unlocked;    
    Plot garden[5];
} Player;

Player p;


void load_user();
void save_user();
void show_inventory();
void show_garden();
void store_gacha();
void plant_seed();
void harvest_plant();
void unlock_land();

// --- LOGIKA FILE & USER ---
void load_user() {
    printf("\nSiapa namamu? ");
    scanf("%s", p.name);
    
    char filename[60];
    sprintf(filename, "%s.txt", p.name);
    
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Selamat datang user baru, %s!\n", p.name);
        p.balance = 1000;
        p.land_unlocked = 3;
        for(int i=0; i<3; i++) p.inv[i] = 0;
        for(int i=0; i<5; i++) p.garden[i].is_occupied = 0;
    } else {
        fscanf(f, "%d %d %d %d %d", &p.balance, &p.land_unlocked, &p.inv[0], &p.inv[1], &p.inv[2]);
        for(int i=0; i<5; i++) {
            fscanf(f, "%d %ld %d", &p.garden[i].type, &p.garden[i].harvest_time, &p.garden[i].is_occupied);
        }
        fclose(f);
        printf("Data %s berhasil dimuat!\n", p.name);
    }
}

void save_user() {
    char filename[60];
    sprintf(filename, "%s.txt", p.name);
    FILE *f = fopen(filename, "w");
    if(f) {
        fprintf(f, "%d %d %d %d %d\n", p.balance, p.land_unlocked, p.inv[0], p.inv[1], p.inv[2]);
        for(int i=0; i<5; i++) {
            fprintf(f, "%d %ld %d\n", p.garden[i].type, p.garden[i].harvest_time, p.garden[i].is_occupied);
        }
        fclose(f);
    }
}

// --- LOGIKA INVENTORY & SORTING ---
void show_inventory() {
    printf("\n=== INVENTORY %s ===\n", p.name);
    int counts[3] = {p.inv[0], p.inv[1], p.inv[2]};
    char *names[3] = {"Bamboo", "Cactus", "Sugarcane"};

    // Kriteria: Sorting (Bubble Sort) berdasarkan jumlah terbanyak
    for(int i=0; i<2; i++) {
        for(int j=0; j<2-i; j++) {
            if(counts[j] < counts[j+1]) {
                int tempC = counts[j]; counts[j] = counts[j+1]; counts[j+1] = tempC;
                char *tempN = names[j]; names[j] = names[j+1]; names[j+1] = tempN;
            }
        }
    }

    int found = 0;
    for(int i=0; i<3; i++) {
        if(counts[i] > 0) {
            printf("- %s: %d\n", names[i], counts[i]);
            found = 1;
        }
    }
    if(!found) printf("(Kosong)\n");
    printf("Saldo: %d koin\n", p.balance);
}

// --- LOGIKA GARDEN & VISUAL ---
void show_garden() {
    time_t now = time(NULL);
    printf("\n=== KEBUN %s ===\n", p.name);
    for(int i=0; i<5; i++) {
        printf("Lahan %d: ", i+1);
        if(i >= p.land_unlocked) {
            printf("[TERKUNCI] (Beli di Toko)\n");
        } else if(!p.garden[i].is_occupied) {
            printf("[ KOSONG ]\n");
        } else {
            char *n = (p.garden[i].type==1)?"Bamboo":(p.garden[i].type==2)?"Cactus":"Sugarcane";
            long diff = p.garden[i].harvest_time - now;
            if(diff <= 0) printf("[%s] -> [SIAP PANEN]\n", n);
            else printf("[%s] -> Sisa waktu: %ldm %lds\n", n, diff/60, diff%60);
        }
    }
}

void plant_seed() {
    printf("\nPilih Bibit: 1. Bamboo  2. Cactus  3. Sugarcane  0. Batal\nPilih: ");
    int t; scanf("%d", &t);
    if(t < 1 || t > 3) return;

    if(p.inv[t-1] <= 0) {
        printf("Kamu tidak punya bibit ini!\n");
        return;
    }

    printf("Tanam di lahan nomor berapa (1-%d)? ", p.land_unlocked);
    int s; scanf("%d", &s); s--;
    if(s >= 0 && s < p.land_unlocked && !p.garden[s].is_occupied) {
        p.inv[t-1]--;
        p.garden[s].is_occupied = 1;
        p.garden[s].type = t;
        // Waktu: Bamboo 10m, Cactus 20m, Sugarcane 35m
        int dur = (t==1)? 600 : (t==2)? 1200 : 2100;
        p.garden[s].harvest_time = time(NULL) + dur;
        printf("Berhasil menanam!\n");
        save_user();
    } else {
        printf("Lahan tidak valid atau sudah terisi!\n");
    }
}

void harvest_plant() {
    printf("\nPilih nomor lahan untuk panen: ");
    int s; scanf("%d", &s); s--;
    if(s >= 0 && s < p.land_unlocked && p.garden[s].is_occupied) {
        if(time(NULL) >= p.garden[s].harvest_time) {
            int price = 0;
            if(p.garden[s].type == 1) price = 80 + rand()%41;   // 80-120
            else if(p.garden[s].type == 2) price = 150 + rand()%101; // 150-250
            else price = 300 + rand()%51; // 300-350
            
            p.balance += price;
            p.garden[s].is_occupied = 0;
            printf("Panen berhasil! Dapat %d koin. Saldo baru: %d\n", price, p.balance);
            save_user();
        } else {
            printf("Tanaman belum siap panen!\n");
        }
    } else {
        printf("Lahan kosong!\n");
    }
}

// --- LOGIKA STORE & GACHA ---
void store_menu() {
    printf("\n=== STORE ===\n");
    printf("1. Gacha Bibit (150 koin)\n");
    printf("2. Beli Lahan Baru (Lahan 4: 1500, Lahan 5: 2700)\n");
    printf("0. Kembali\nPilih: ");
    int c; scanf("%d", &c);

    if(c == 1) {
        if(p.balance < 150) { printf("Koin kurang!\n"); return; }
        p.balance -= 150;
        int r = rand() % 100;
        if(r < 50) { p.inv[0]++; printf("Dapat Bamboo!\n"); }          // 50%
        else if(r < 85) { p.inv[1]++; printf("Dapat Cactus!\n"); }     // 35%
        else { p.inv[2]++; printf("Dapat Sugarcane!\n"); }             // 15%
    } else if(c == 2) {
        if(p.land_unlocked >= 5) {
            printf("Semua lahan sudah terbuka!\n");
        } else {
            int cost = (p.land_unlocked == 3) ? 1500 : 2700;
            printf("Beli lahan seharga %d? (1. Ya, 0. Tidak): ", cost);
            int y; scanf("%d", &y);
            if(y == 1 && p.balance >= cost) {
                p.balance -= cost;
                p.land_unlocked++;
                printf("Lahan berhasil dibuka!\n");
            } else printf("Saldo kurang atau dibatalkan.\n");
        }
    }
    save_user();
}

// --- MAIN LOOP ---
int main() {
    srand(time(NULL));
    load_user();

    int menu;
    while(1) {
        printf("\n--- MAIN MENU (%s) ---\n", p.name);
        printf("1. Garden\n2. Inventory\n3. Store\n4. Change User\n0. Exit\nPilih: ");
        if(scanf("%d", &menu) != 1) break;

        switch(menu) {
            case 1:
                show_garden();
                printf("1. Harvest  2. Plant  0. Main Menu: ");
                int g; scanf("%d", &g);
                if(g == 1) harvest_plant();
                else if(g == 2) plant_seed();
                break;
            case 2:
                show_inventory();
                break;
            case 3:
                store_menu();
                break;
            case 4:
                save_user();
                load_user();
                break;
            case 0:
                save_user();
                printf("Thankyou for playing!\n");
                return 0;
            default:
                printf("please input valid number!\n");
        }
    }
    return 0;
}