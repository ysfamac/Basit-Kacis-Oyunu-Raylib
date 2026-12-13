#include "raylib.h"
#include <stdio.h>  
#include <stdlib.h> 

// --- SABİTLER ---
#define DUSMAN_SAYISI 5
#define KARE_BOYUT 40
#define BOSLUK 20
#define SKOR_SAYISI 5      
#define DOSYA_ADI "skorlar.txt"

// --- YAPILAR (STRUCTS) ---
typedef struct {
    float x;
    float y;
    Texture2D doku; 
} Oyuncu;

typedef struct {
    float x;
    float y;
    float hiz;     // Her düşmanın kendi hızı var
    bool aktif;
    Texture2D doku;
} Dusman;

// --- FONKSİYON PROTOTİPLERİ ---
void SkorlariYukle(int *skorListesi);
void SkorlariKaydet(int *skorListesi);
void SkorlariSirala(int *skorListesi); 
void DusmaniGuvenliYereKoy(Dusman *dusman, Dusman *tumDusmanlar, int index);
void OyuncuyuGuncelle(Oyuncu *p); 

// -------------------------------------------------------------------------

int main() 
{
    InitWindow(800, 450, "Kacis Oyunu - Hizlanan Versiyon");
    SetTargetFPS(60);

    // --- RESİM YÜKLEME ---
    Texture2D resimOyuncu = LoadTexture("oyuncu.png");
    Texture2D resimDusman = LoadTexture("dusman.png");

    // --- STRUCT BAŞLATMA ---
    Oyuncu oyuncu;
    oyuncu.x = 400;
    oyuncu.y = 400;
    oyuncu.doku = resimOyuncu;

    Dusman dusmanlar[DUSMAN_SAYISI]; 

    // Düşmanları başlat
    for (int i = 0; i < DUSMAN_SAYISI; i++) {
        dusmanlar[i].hiz = 4.0f; // Başlangıç hızı 4
        dusmanlar[i].doku = resimDusman;
        dusmanlar[i].aktif = true;
        dusmanlar[i].x = -1000; 
        dusmanlar[i].y = -1000;
    }
    // Güvenli yerleştirme
    for (int i = 0; i < DUSMAN_SAYISI; i++) {
        DusmaniGuvenliYereKoy(&dusmanlar[i], dusmanlar, i);
    }

    // --- SKOR SİSTEMİ ---
    int enIyiSkorlar[SKOR_SAYISI] = {0};
    SkorlariYukle(enIyiSkorlar); 

    int anlikSkor = 0;
    bool oyunBitti = false;
    bool skorKaydedildi = false; 

    // --- OYUN DÖNGÜSÜ ---
    while (!WindowShouldClose()) 
    {
        if (!oyunBitti) 
        {
            // Pointer ile oyuncu güncelleme
            OyuncuyuGuncelle(&oyuncu);

            // Düşman Hareketleri
            for (int i = 0; i < DUSMAN_SAYISI; i++) {
                dusmanlar[i].y += dusmanlar[i].hiz;

                // Düşman ekranın altına indi mi?
                if (dusmanlar[i].y > 450) {
                    DusmaniGuvenliYereKoy(&dusmanlar[i], dusmanlar, i);
                    anlikSkor++;
                    
                    // --- HIZ ARTIRMA MANTIĞI BURADA ---
                    // Hız 10'dan küçükse artır, 10'a ulaşınca sabitle
                    if (dusmanlar[i].hiz < 10.0f) {
                        dusmanlar[i].hiz += 0.5f; // Her geçişte 0.5 hızlanır (Fark edilir artış)
                        
                        // Eğer 10'u geçerse 10'a geri çek (Limit)
                        if (dusmanlar[i].hiz > 10.0f) {
                            dusmanlar[i].hiz = 10.0f;
                        }
                    }
                }

                // Çarpışma Kontrolü
                Rectangle rDusman = { dusmanlar[i].x, dusmanlar[i].y, KARE_BOYUT, KARE_BOYUT };
                Rectangle rOyuncu = { oyuncu.x + 4, oyuncu.y + 4, 32, 32 }; 

                if (CheckCollisionRecs(rOyuncu, rDusman)) {
                    oyunBitti = true;
                }
            }
        } 
        else 
        {
            // Oyun Bitti - Kayıt İşlemleri
            if (!skorKaydedildi) {
                if (anlikSkor > enIyiSkorlar[SKOR_SAYISI - 1]) {
                    enIyiSkorlar[SKOR_SAYISI - 1] = anlikSkor;
                    SkorlariSirala(enIyiSkorlar); 
                    SkorlariKaydet(enIyiSkorlar); 
                }
                skorKaydedildi = true;
            }

            // 'R' ile Resetleme
            if (IsKeyPressed(KEY_R)) {
                oyuncu.x = 400;
                anlikSkor = 0;
                oyunBitti = false;
                skorKaydedildi = false;

                // Düşmanları sıfırla
                for (int i = 0; i < DUSMAN_SAYISI; i++) {
                    dusmanlar[i].hiz = 4.0f; // Hızı tekrar 4'e düşür
                    dusmanlar[i].x = -1000;
                    dusmanlar[i].y = -1000;
                }
                for (int i = 0; i < DUSMAN_SAYISI; i++) {
                    DusmaniGuvenliYereKoy(&dusmanlar[i], dusmanlar, i);
                }
            }
        }

        // --- ÇİZİM ---
        BeginDrawing();
            ClearBackground(BLACK);

            if (!oyunBitti) {
                // Oyuncu
                DrawTexturePro(oyuncu.doku, 
                    (Rectangle){0, 0, (float)oyuncu.doku.width, (float)oyuncu.doku.height},
                    (Rectangle){oyuncu.x, oyuncu.y, KARE_BOYUT, KARE_BOYUT},
                    (Vector2){0,0}, 0.0f, WHITE);

                // Düşmanlar
                for (int i = 0; i < DUSMAN_SAYISI; i++) {
                    DrawTexturePro(dusmanlar[i].doku, 
                        (Rectangle){0, 0, (float)dusmanlar[i].doku.width, (float)dusmanlar[i].doku.height},
                        (Rectangle){dusmanlar[i].x, dusmanlar[i].y, KARE_BOYUT, KARE_BOYUT},
                        (Vector2){0,0}, 0.0f, WHITE);
                }

                DrawText(TextFormat("SKOR: %i", anlikSkor), 10, 10, 20, GREEN);
                DrawText(TextFormat("EN YUKSEK: %i", enIyiSkorlar[0]), 10, 35, 20, GOLD);
                
                // Debug (Hız kontrolü için ekrana yazdıralım - istersen silebilirsin)
                // DrawText(TextFormat("HIZ: %.1f", dusmanlar[0].hiz), 700, 10, 20, PURPLE);
            } 
            else {
                DrawText("OYUN BITTI!", 270, 100, 40, RED);
                DrawText(TextFormat("Skorunuz: %i", anlikSkor), 340, 150, 20, LIGHTGRAY);
                
                DrawText("--- LIDER TABLOSU ---", 290, 200, 20, GOLD);
                for(int k=0; k<SKOR_SAYISI; k++) {
                    DrawText(TextFormat("%d. %d", k+1, enIyiSkorlar[k]), 350, 230 + (k*25), 20, WHITE);
                }

                DrawText("'R' ile Tekrar Oyna", 280, 400, 20, GRAY);
            }
        EndDrawing();
    }

    UnloadTexture(resimOyuncu);
    UnloadTexture(resimDusman);
    CloseWindow();
    return 0;
}

// --- FONKSİYON TANIMLARI ---

void OyuncuyuGuncelle(Oyuncu *p) {
    if ((IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) && p->x < (800 - KARE_BOYUT)) {
        p->x += 7; 
    }
    if ((IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) && p->x > 0) {
        p->x -= 7;
    }
}

void DusmaniGuvenliYereKoy(Dusman *dusman, Dusman *tumDusmanlar, int index) {
    bool uygun = false;
    while (!uygun) {
        uygun = true;
        float ax = GetRandomValue(0, 800 - KARE_BOYUT);
        float ay = GetRandomValue(-400, -50);
        Rectangle adayKutu = { ax, ay, KARE_BOYUT, KARE_BOYUT };

        for (int j = 0; j < DUSMAN_SAYISI; j++) {
            if (index == j) continue;
            Rectangle yasakBolge = { 
                tumDusmanlar[j].x - BOSLUK, tumDusmanlar[j].y - BOSLUK, 
                KARE_BOYUT + (BOSLUK * 2), KARE_BOYUT + (BOSLUK * 2) 
            };
            if (CheckCollisionRecs(adayKutu, yasakBolge)) {
                uygun = false;
                break; 
            }
        }
        if (uygun) {
            dusman->x = ax; 
            dusman->y = ay;
        }
    }
}

void SkorlariYukle(int *skorListesi) {
    FILE *dosya = fopen(DOSYA_ADI, "r");
    if (dosya == NULL) {
        for (int i = 0; i < SKOR_SAYISI; i++) skorListesi[i] = 0;
        return;
    }
    for (int i = 0; i < SKOR_SAYISI; i++) {
        fscanf(dosya, "%d", &skorListesi[i]);
    }
    fclose(dosya);
}

void SkorlariKaydet(int *skorListesi) {
    FILE *dosya = fopen(DOSYA_ADI, "w");
    if (dosya == NULL) return;
    for (int i = 0; i < SKOR_SAYISI; i++) {
        fprintf(dosya, "%d\n", skorListesi[i]);
    }
    fclose(dosya);
}

void SkorlariSirala(int *skorListesi) {
    for (int i = 0; i < SKOR_SAYISI - 1; i++) {
        for (int j = 0; j < SKOR_SAYISI - i - 1; j++) {
            if (skorListesi[j] < skorListesi[j + 1]) {
                int gecici = skorListesi[j];
                skorListesi[j] = skorListesi[j + 1];
                skorListesi[j + 1] = gecici;
            }
        }
    }
}
