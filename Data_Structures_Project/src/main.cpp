#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <string>

#include "Ekran.h"
#include "Rectangle.h"
#include "Triangle.h"
#include "Star.h"
#include "AnaListe.h"
#include "SekilListesi.h"
#include "Dosya.h"

// --- Platform Bağımsız Başlıklar ve Tanımlar ---
#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#define CLEAR_SCREEN "cls"
#define PAUSE(ms) Sleep(ms)
#else
#include <unistd.h>
#include <termios.h>
#include <stdio.h>
#include <sys/select.h>
#define CLEAR_SCREEN "clear"
#define PAUSE(ms) usleep(ms * 1000)

// macOS/Linux Helper Fonksiyonları
struct termios oldt, newt;
int _kbhit(void)
{
    struct timeval tv;
    fd_set rdfs;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    FD_ZERO(&rdfs);
    FD_SET(STDIN_FILENO, &rdfs);
    select(STDIN_FILENO + 1, &rdfs, NULL, NULL, &tv);
    return FD_ISSET(STDIN_FILENO, &rdfs);
}
int _getch() { return getchar(); }
void enable_raw_mode()
{
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
}
void disable_raw_mode()
{
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
}
#endif
// -----------------------------------------------

// program modları
enum class ProgramMode
{
    ListNavigation,
    ShapeInteraction
};

// şekil listesini rasgele oluşturma
SekilListesi *rastgeleSekilListesiDoldur()
{
    SekilListesi *yeniListe = new SekilListesi();
    char karakterler[] = {'*', '#', '+', 'o'};

    // şekil sayısı 2-7 araasında rasgele oluşturma
    int olusturulacakSekilSayisi = 2 + (rand() % 6);

    for (int i = 0; i < olusturulacakSekilSayisi; i++)
    {
        int rZ = rand() % 10;
        char rChar = karakterler[rand() % 4];

        int rW, rH;
        int maxX, maxY;
        int rX, rY;
        int secim = rand() % 3; // şekil türü seçimi

        if (secim == 0)
        { // dikdörtgen
            rW = 5 + (rand() % 15);
            rH = 3 + (rand() % 7);
        }
        else if (secim == 1)
        { // üçgen
            rH = 3 + (rand() % 6);
            rW = 2 * (rH - 1) + 1;
        }
        else
        { // yıldız
            rH = 3 + (rand() % 6);
            rW = 2 * ((rH - 1) / 2) + 1;
        }

        maxY = CIZIM_YUKSEKLIGI - rH;
        rY = rand() % (maxY + 1);

        int max_available_width = EKRAN_GENISLIK - rW;
        int rX_range = max_available_width - MIN_X_CIZIM;

        if (rX_range < 0)
        {
            rX = MIN_X_CIZIM;
        }
        else
        {
            rX = MIN_X_CIZIM + (rand() % (rX_range + 1));
        }

        if (secim == 0)
        {
            yeniListe->ekle(new Rectangle(rX, rY, rZ, rChar, rW, rH));
        }
        else if (secim == 1)
        {
            yeniListe->ekle(new Triangle(rX, rY, rZ, rChar, rH));
        }
        else
        {
            yeniListe->ekle(new Star(rX, rY, rZ, rChar, rH));
        }
    }
    return yeniListe;
}

int main()
{

#ifndef _WIN32
    enable_raw_mode();
#endif

    srand(time(NULL));
    Ekran ekran;
    AnaListe anaListe;
    DosyaYonetimi dosyaYonetimi;

    // GİRİŞŞ
    system(CLEAR_SCREEN);
    std::cout << "Hosgeldiniz!\n";
    std::cout << "1. Rasgele Olustur\n";
    std::cout << "2. Dosyadan Oku\n";
    std::cout << "Seciminiz: ";

    char secim;
    std::cin >> secim;

    if (secim == '2')
    {
        // dosyadan okuma
        dosyaYonetimi.DosyadanOku(&anaListe);
        // eğer dosya yoksa veya boşsa rastgele oluştur-güvenlik için
        if (anaListe.say() == 0)
        {
            for (int i = 0; i < 20; i++)
                anaListe.ekle(rastgeleSekilListesiDoldur());
        }
    }
    else
    {
        for (int i = 0; i < 20; i++)
        {
            anaListe.ekle(rastgeleSekilListesiDoldur());
        }
    }

    ProgramMode mode = ProgramMode::ListNavigation;
    int aktifSekilIndeksi = 0;

    bool calisiyor = true;
    char komut = 0;

    while (calisiyor)
    {

        SekilListesi *aktifSekilListesi = anaListe.getAktifListe();
        int sekilSayisi = (aktifSekilListesi != nullptr) ? aktifSekilListesi->say() : 0;

        // 1.GİRDİ KONTROLÜ
        if (_kbhit())
        {
            komut = _getch();

            // LİSTE GEZİNİM MODU
            if (mode == ProgramMode::ListNavigation)
            {

                if (komut == 'w')
                {
                    anaListe.gezinGeri();
                }
                if (komut == 's')
                {
                    anaListe.gezinIleri();
                }

                if (komut == 'f')
                {
                    mode = ProgramMode::ShapeInteraction;
                }

                if (komut == 'c')
                {
                    anaListe.silAktifDugum();
                    continue;
                }
                // programı kapatıp kaydetmek için
                if (komut == 'k')
                {
                    calisiyor = false;
                }
            }
            // ŞEKİL ETKİLEŞİM MODU
            else if (mode == ProgramMode::ShapeInteraction)
            {

                if (komut == 'g')
                {
                    mode = ProgramMode::ListNavigation;
                    aktifSekilIndeksi = 0; // Seçimi sıfırla
                }
                if (aktifSekilListesi == nullptr || aktifSekilListesi->say() == 0)
                    continue;

                int sekilSayisi = aktifSekilListesi->say();

                if (komut == 'c')
                {
                    aktifSekilListesi->sil(aktifSekilIndeksi);

                    if (aktifSekilListesi->say() == 0)
                    {
                        // tek yönlü liste boş düğümü sil
                        anaListe.silAktifDugum();

                        aktifSekilIndeksi = 0;

                        // eğer ana liste boşaldıysa programı kapat
                        if (anaListe.say() == 0)
                        {
                            calisiyor = false;
                        }
                        continue;
                    }

                    // eğer liste boşalmadıysa indeks düzeltmesi yap
                    int kalanSayi = aktifSekilListesi->say();
                    if (aktifSekilIndeksi >= kalanSayi)
                    {
                        aktifSekilIndeksi = kalanSayi - 1;
                        if (aktifSekilIndeksi < 0)
                            aktifSekilIndeksi = 0;
                    }

                    continue;
                }

                if (komut == 'q')
                {
                    aktifSekilIndeksi--;
                    if (aktifSekilIndeksi < 0)
                        aktifSekilIndeksi = 0;
                }
                if (komut == 'e')
                {
                    aktifSekilIndeksi++;
                    if (aktifSekilIndeksi >= sekilSayisi)
                        aktifSekilIndeksi = sekilSayisi - 1;
                }

                Shape *aktifSekil = aktifSekilListesi->get(aktifSekilIndeksi);
                if (aktifSekil != nullptr)
                {
                    if (komut == 'w')
                    {
                        if (aktifSekil->y > 0)
                            aktifSekil->y--;
                    }
                    if (komut == 's')
                    {
                        if (aktifSekil->y + aktifSekil->getYukseklik() < CIZIM_YUKSEKLIGI)
                            aktifSekil->y++;
                    }
                    if (komut == 'a')
                    {
                        if (aktifSekil->x > MIN_X_CIZIM)
                        {
                            aktifSekil->x--;
                        }
                    }
                    if (komut == 'd')
                    {
                        if (aktifSekil->x + aktifSekil->getGenislik() < EKRAN_GENISLIK)
                            aktifSekil->x++;
                    }
                }
            }
        }

        // ÇİZİM
        system(CLEAR_SCREEN);
        ekran.Temizle();

        ekran.AnaListeCiz(&anaListe);

        if (aktifSekilListesi != nullptr && sekilSayisi > 0)
        {

            Shape *sekilDizisi[sekilSayisi];
            aktifSekilListesi->diziyeAktar(sekilDizisi);

            // Eğer Şekil modundaysak aktif şekli işaretle
            if (mode == ProgramMode::ShapeInteraction)
            {
                Shape *aktifSekil = aktifSekilListesi->get(aktifSekilIndeksi);
                if (aktifSekil != nullptr)
                {
                    char eskiKarakter = aktifSekil->karakter;
                    // aktifSekil->karakter = '@';
                    ekran.Ciz(sekilDizisi, sekilSayisi);
                    aktifSekil->karakter = eskiKarakter;
                }
            }
            else
            {
                // liste gezinim modundaysak sadece şekilleri çiz
                ekran.Ciz(sekilDizisi, sekilSayisi);
            }
        }

        // alt menüyü yaz
        if (mode == ProgramMode::ListNavigation)
        {
            ekran.MenuCiz("(ws) Hareket  (f) Listeyi Seç  (c) Sil (k) Kaydet&Cikis \n");
        }
        else
        {
            ekran.MenuCiz("(awsd) Hareket  (q) Onceki Sekil  (e) Sonraki Sekil  (c) Sekil Sil  (g) Listeye Don (k) Kaydet&Cikis \n");
        }

        ekran.Yazdir();
        PAUSE(30);
    }
    // ÇIKIŞTA KAYDETME
    system(CLEAR_SCREEN);
    std::cout << "Program kapatiliyor ve veriler kaydediliyor...\n";
    dosyaYonetimi.DosyayaYaz(&anaListe);

    return 0;
}