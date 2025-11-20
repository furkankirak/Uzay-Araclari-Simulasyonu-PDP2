# Uzay-Araclari-Simulasyonu-PDP2

Bu depo, çeşitli gezegenler arası yıldızlararası seyahatin C tabanlı bir simülasyonunu içerir. Proje, sınıflar (classes), kalıtım (inheritance) ve çok biçimlilik (polymorphism) gibi kavramları taklit etmek için yapılar (structs) ve fonksiyon işaretçileri (function pointers) kullanılarak nesne yönelimli bir yaklaşımla tasarlanmıştır.

Simülasyon; gezegenler, uzay araçları ve yolcular için başlangıç verilerini metin dosyalarından okur ve ardından zamanın ilerlediği, uzay araçlarının gezegenler arasında seyahat ettiği ve yolcuların bulundukları konumun yerel koşullarına göre yaşlandığı sıra tabanlı bir döngü çalıştırır.

## Temel Özellikler

* **C'de Nesne Yönelimli Tasarım:** Yapılar ve fonksiyon işaretçileri kullanarak sınıfları, kalıtımı ve sanal fonksiyonları taklit eder.
* **Gezegen Çeşitliliği:** Her biri kendine özgü özelliklere sahip farklı gezegen türlerini (Karasal, Gaz Devi, Buz Devi, Cüce) içerir.
* **Zaman Yönetimi:** Evrensel bir saat ve her gezegenin dönme periyoduna göre ilerleyen bireysel yerel saatler içerir.
* **Yolcu Yaşlanma Simülasyonu:** Yolcuların, yolda olmalarına veya kendi yaşlanma çarpanına (`yaslanmaCarpani`) sahip belirli bir gezegende bulunmalarına bağlı olarak farklı hızlarda tükenen bir yaşam süreleri vardır.
* **Dinamik Durum Simülasyonu:** Uzay araçları "Bekliyor", "Yolda", "Vardi" ve "IMHA" gibi durumlardan geçer.
* **Veri Odaklı Başlatma:** Simülasyonun başlangıç durumu basit metin dosyaları aracılığıyla yapılandırılır.
* **Konsol Arayüzü:** Tüm gezegenlerin ve uzay araçlarının durumunu gösteren net, sürekli güncellenen bir konsol çıktısı sağlar.

## Proje Yapısı

```
.
├── Araclar.txt            # Uzay araçları için veri dosyası
├── Gezegenler.txt         # Gezegenler için veri dosyası
├── Kisiler.txt            # Yolcular için veri dosyası
├── makefile               # Derleme ve çalıştırma betiği
├── bin/                   # Nihai yürütülebilir dosya için çıktı dizini
├── doc/                   # Dokümantasyon (varsa)
├── include/               # Veri yapılarını tanımlayan başlık dosyaları (.h)
├── lib/                   # Derlenmiş nesne dosyaları (.o) için çıktı dizini
└── src/                   # Uygulama mantığını içeren kaynak kod dosyaları (.c)
```

# Temel Kavramlar

### C'de Kalıtım (Inheritance)

Proje, bir "türetilmiş sınıf" yapısının ilk üyesi olarak bir "temel sınıf" yapısını gömerek sınıf kalıtımını simüle eder. Örneğin, `BuzDeviGezegen` yapısı, `super` adında bir `Gezegen` yapısı içerir. Bu, bir `BuzDeviGezegen` işaretçisinin güvenli bir şekilde bir `Gezegen` işaretçisine dönüştürülmesine (cast edilmesine) olanak tanır.

Çok biçimlilik (polymorphism), temel yapıdaki fonksiyon işaretçileri aracılığıyla sağlanır. Bu işaretçiler, ilgili kurucu (constructor) fonksiyonlarda türetilmiş yapıların spesifik uygulamalarına atanır.

```c
// BuzDeviGezegen.c dosyasında
BuzDeviGezegen new_BuzDeviGezegen(...) {
    // ...
    this->super = new_Gezegen(...);
    // Spesifik uygulamanın temel 'sınıf' fonksiyon işaretçisine atanması
    this->super->yaslanmaCarpaniAyarla = &yaslanmaCarpaniayarla;
    // ...
}
```

### Zaman ve Yaşlanma

Simülasyon her adımda bir standart saat ilerler. Her gezegenin, gün uzunluğundan (gunKacSaat) etkilenen bir yerel saati vardır. Bir uzay aracındaki yolcular seyahat ederken standart bir oranda yaşlanırlar. Bir gezegene kenetlendiklerinde, yaşlanmaları gezegenin benzersiz yaslanmaCarpani (yaşlanma faktörü) tarafından belirlenir. Bir yolcunun kalan ömrü (kalanOmur) sıfıra ulaşırsa, artık hayatta kabul edilmez. Bir uzay aracındaki tüm yolcular ölürse, uzay aracının durumu IMHA (Yok Oldu) olarak değişir.

## Veri Dosyası Formatı

Simülasyon aşağıdaki metin dosyaları kullanılarak başlatılır. Veriler `#` karakteri ile ayrılır.

*   **`Gezegenler.txt`**
    *   Format: `[Ad]#[Tür Kodu]#[Bir Gündeki Saat]#[Başlangıç Tarihi]`
    *   Örnek: `A#0#24#01.05.2025`
    *   Tür Kodları: `0` (Kayac Gezegen), `1` (Gaz Devi Gezegen), `2` (Buz Devi Gezegen), `3` (Cüce Gezegen).

*   **`Araclar.txt`**
    *   Format: `[Ad]#[Kalkış Gezegeni]#[Varış Gezegeni]#[Kalkış Tarihi]#[Saat Cinsinden Toplam Mesafe]`
    *   Örnek: `X#E#D#01.05.2025#220`

*   **`Kisiler.txt`**
    *   Format: `[Ad]#[Yaş]#[Kalan Ömür]#[Uzay Aracı Adı]`
    *   Örnek: `Kisi1#47#230#M`

## Nasıl Derlenir ve Çalıştırılır

Proje, kolay derleme ve yürütme için bir `makefile` kullanır. `gcc` ve `make` araçlarının yüklü olduğundan emin olun.

1.  **Depoyu klonlayın:**
    ```sh
	git clone https://github.com/furkankirak/Uzay-Araclari-Simulasyonu-PDP2.git
	cd Uzay-Araclari-Simulasyonu-PDP2
    ```

2.  **Simülasyonu tek bir komutla derleyin ve çalıştırın:**

	Linux için
	
    ```sh
    make
    ```
	
	Windows için 
	
	  ```cmd
    mingw32-make
    ```
	Bu işlem tüm kaynak dosyaları derleyecek ve simülasyonu hemen başlatacaktır.
