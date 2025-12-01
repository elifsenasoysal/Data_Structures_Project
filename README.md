# Data_Structures_Project

Proje, iç içe geçmiş bağlı listeler (**Doubly** ve **Singly Linked Lists**) üzerinde şekil nesnelerinin yönetimini, **polimorfizm** ile çizimini ve **dosya işlemlerini** kapsayan bir konsol uygulamasıdır.

## 🚀 Proje Özellikleri

### 1. Çok Katmanlı Veri Yapısı
* **Ana Liste:** Çift yönlü bağlı liste (*Doubly Linked List*). Her düğümü bir şekil listesi tutar.
* **Şekil Listesi:** Tek yönlü bağlı liste (*Singly Linked List*). İçerisinde polimorfik şekil nesnelerini tutar.

### 2. Nesne Yönelimli Programlama (OOP)
* `Shape` soyut sınıfından türetilen `Rectangle`, `Triangle` ve `Star` sınıfları.
* Sanal metotlar (`virtual draw`, `virtual tipGetir`) ile çok biçimlilik (Polymorphism).

### 3. Görselleştirme ve Render Motoru
* Konsol ekranı 2 boyutlu bir karakter matrisi (**buffer**) olarak yönetilir.
* "Double Buffering" mantığına benzer bir yapı ile titremesiz çizim yapılır.
* Düğümler için özel 3 satırlık görsel kutular ve **sayfalama (paging/scrolling)** sistemi.

### 4. Dosya İşlemleri (Serialization)
* Program kapanırken tüm veri yapısı (koordinatlar, boyutlar, tipler) `veriler.txt` dosyasına kaydedilir.
* Açılışta bu dosyadan okuma yapılarak nesneler dinamik olarak tekrar oluşturulur.

## 🧠 Sınıf Hiyerarşisi

* **Yönetim Sınıfları:** `AnaListe`, `SekilListesi`, `DosyaYonetimi`
* **Düğüm Sınıfları:** `AnaDugum`, `SekilDugum`
* **Görselleştirme:** `Ekran` (Buffer yönetimi ve çizim algoritmaları)
* **Şekiller:**
    * `Shape` (Abstract Base - Soyut Sınıf)
    * `Rectangle`
    * `Triangle` (2n+1 piramit mantığı)
    * `Star` (Elmas desenli yıldız mantığı)
Star (Elmas desenli yıldız mantığı)
