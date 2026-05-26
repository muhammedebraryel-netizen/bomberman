#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <optional>
#include <cmath>
#include <string>
#include <vector>

// Harita ayarlari
const unsigned int satir_sayisi = 9;
const unsigned int sutun_sayisi = 13;
const float kare_boyutu = 64.f;

enum HucreTipi {
    BOS = 0,
    KIRILAMAZ_DUVAR = 1,
    KIRILABILIR_KUTU = 2
};

int main() {
    // pencere
    sf::RenderWindow pencere(sf::VideoMode(sf::Vector2u(sutun_sayisi * kare_boyutu, satir_sayisi * kare_boyutu)), "Bomberman");
    pencere.setFramerateLimit(60);

    // harita
    int harita[satir_sayisi][sutun_sayisi] = {
        {0, 0, 0, 2, 2, 0, 2, 0, 2, 2, 0, 0, 0},
        {0, 1, 2, 1, 2, 1, 0, 1, 2, 1, 2, 1, 0},
        {2, 2, 2, 2, 0, 2, 2, 2, 0, 2, 2, 2, 2},
        {0, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 0},
        {2, 0, 2, 0, 2, 2, 0, 2, 2, 0, 2, 0, 2},
        {0, 1, 2, 1, 2, 1, 2, 1, 2, 1, 2, 1, 0},
        {2, 2, 2, 2, 0, 2, 2, 2, 0, 2, 2, 2, 2},
        {0, 1, 2, 1, 2, 1, 0, 1, 2, 1, 2, 1, 0},
        {0, 0, 0, 2, 2, 0, 2, 0, 2, 2, 0, 0, 0}
    };

    // zemin ve duvar
    sf::RectangleShape kare(sf::Vector2f(kare_boyutu, kare_boyutu));
    kare.setOutlineThickness(-1.f);
    kare.setOutlineColor(sf::Color(50, 50, 50));

    // oyuncu karakteri
    sf::CircleShape oyuncu(kare_boyutu / 2.5f);
    oyuncu.setFillColor(sf::Color::Blue);
    oyuncu.setOrigin(sf::Vector2f(oyuncu.getRadius(), oyuncu.getRadius()));

    // oyuncu baslangic yeri
    sf::Vector2f oyuncuKonum(kare_boyutu / 2.f, kare_boyutu / 2.f);
    float hiz = 4.0f;
    // düşman
    sf::CircleShape dusman(kare_boyutu / 2.5f);

    dusman.setFillColor(sf::Color::Red);

    dusman.setOrigin(sf::Vector2f(
        dusman.getRadius(),
        dusman.getRadius()
    ));

    sf::Vector2f dusmanKonum(
        11 * kare_boyutu + kare_boyutu / 2.f,
        7 * kare_boyutu + kare_boyutu / 2.f
    );

    float dusmanHiz = 2.0f;

    // yön
    int yonX = -1;
    int yonY = 0;                                   
    // oyuncu yaşıyor mu
    bool oyuncuHayatta = true;
    // skor
    int skor = 0;
    // menü kontrolü
    bool oyunBasladi = false;

    // ölüm sonrası bekleme
    sf::Clock olumSaat;
    // bomba şekli
    sf::CircleShape bomba(kare_boyutu / 4.f);

    bomba.setFillColor(sf::Color::Black);

    bomba.setOrigin(sf::Vector2f(bomba.getRadius(), bomba.getRadius()));

    
    bool bombaVar = false;

   
    sf::Vector2f bombaKonum;

    
    sf::Clock bombaSaat;

    
    bool patlamaVar = false;

    
    sf::Clock patlamaSaat;

    sf::RectangleShape patlama(sf::Vector2f(kare_boyutu, kare_boyutu));

    patlama.setFillColor(sf::Color::Yellow);

    
    while (pencere.isOpen()) {

        while (const std::optional<sf::Event> olay = pencere.pollEvent()) {
            // space ile bomba bırak
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
            {
                if (!bombaVar && !patlamaVar)
                {
                    int bombaSatir = oyuncuKonum.y / kare_boyutu;
                    int bombaSutun = oyuncuKonum.x / kare_boyutu;

                    bombaKonum.x = bombaSutun * kare_boyutu + kare_boyutu / 2.f;
                    bombaKonum.y = bombaSatir * kare_boyutu + kare_boyutu / 2.f;

                    bombaVar = true;

                    // süreyi başlat
                    bombaSaat.restart();
                }
            }
            if (olay->is<sf::Event::Closed>())
                pencere.close();
        }

        
        // yeni konum
        sf::Vector2f yeniKonum = oyuncuKonum;
        // düşman hareketi
        sf::Vector2f yeniDusmanKonum = dusmanKonum;

        yeniDusmanKonum.x += yonX * dusmanHiz;
        yeniDusmanKonum.y += yonY * dusmanHiz;

        int dusmanSutun = yeniDusmanKonum.x / kare_boyutu;
        int dusmanSatir = yeniDusmanKonum.y / kare_boyutu;

        // çarpışma kontrolü
        if (harita[dusmanSatir][dusmanSutun] == BOS)
        {
            dusmanKonum = yeniDusmanKonum;
        }
        else
        {
            // rastgele yön değiştir
            int rastgele = rand() % 4;

            if (rastgele == 0)
            {
                yonX = 1;
                yonY = 0;
            }

            if (rastgele == 1)
            {
                yonX = -1;
                yonY = 0;
            }

            if (rastgele == 2)
            {
                yonX = 0;
                yonY = 1;
            }

            if (rastgele == 3)
            {
                yonX = 0;
                yonY = -1;
            }
        }
        // enter ile başlat
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
        {
            oyunBasladi = true;
        }
        if (oyunBasladi && oyuncuHayatta)
           
        {
            // hareket
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
                yeniKonum.y -= hiz;

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                yeniKonum.y += hiz;

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
                yeniKonum.x -= hiz;

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
                yeniKonum.x += hiz;
        }

        // oyuncunun bulunduđu kareyi hesapla
        int sutun = yeniKonum.x / kare_boyutu;
        int satir = yeniKonum.y / kare_boyutu;

        // harita siniri kontrolü
        if (satir >= 0 && satir < satir_sayisi &&
            sutun >= 0 && sutun < sutun_sayisi)
        {
            // sadece bos karede hareket etsin
            if (harita[satir][sutun] == BOS)
            {
                oyuncuKonum = yeniKonum;
            }
        }

        oyuncu.setPosition(oyuncuKonum);
        // düşman oyuncuya değdi mi
        float farkX = abs(oyuncuKonum.x - dusmanKonum.x);
        float farkY = abs(oyuncuKonum.y - dusmanKonum.y);

        if (farkX < kare_boyutu / 2.f &&
            farkY < kare_boyutu / 2.f)
        {
            oyuncuHayatta = false;

            olumSaat.restart();
        }
        if (oyuncuHayatta)
            oyuncu.setFillColor(sf::Color::Blue);
        else
            oyuncu.setFillColor(sf::Color::Red);
        // yeniden başlat
        if (!oyuncuHayatta)
        {
            if (olumSaat.getElapsedTime().asSeconds() >= 2.f)
            {
                oyuncuKonum = sf::Vector2f(
                    kare_boyutu / 2.f,
                    kare_boyutu / 2.f
                );

                oyuncuHayatta = true;
            }
        }
        // bomba patlama kontrolü
        if (bombaVar)
        {
            if (bombaSaat.getElapsedTime().asSeconds() >= 3.f)
            {
                bombaVar = false;

                patlamaVar = true;

                patlamaSaat.restart();
            }
        }

        // patlama kısa süre görünsün
        if (patlamaVar)
        {
            if (patlamaSaat.getElapsedTime().asSeconds() >= 0.5f)
            {
                patlamaVar = false;
            }
        }
        // patlama kutuları kırsın
        if (patlamaVar)
        {
            int merkezSatir = bombaKonum.y / kare_boyutu;
            int merkezSutun = bombaKonum.x / kare_boyutu;

            // orta
            harita[merkezSatir][merkezSutun] = BOS;

            // sağ
            if (merkezSutun + 1 < sutun_sayisi)
            {
                if (harita[merkezSatir][merkezSutun + 1] == KIRILABILIR_KUTU)
                {
                    harita[merkezSatir][merkezSutun + 1] = BOS;
                    skor += 10;
                }
            }

            // sol
            if (merkezSutun - 1 >= 0)
            {
                if (harita[merkezSatir][merkezSutun - 1] == KIRILABILIR_KUTU)
                {
                    harita[merkezSatir][merkezSutun - 1] = BOS;
                    skor += 10;
                }
            }

            // üst
            if (merkezSatir - 1 >= 0)
            {
                if (harita[merkezSatir - 1][merkezSutun] == KIRILABILIR_KUTU)
                {
                    harita[merkezSatir - 1][merkezSutun] = BOS;
                    skor += 10;
                }
            }

            // alt
            if (merkezSatir + 1 < satir_sayisi)
            {
                if (harita[merkezSatir + 1][merkezSutun] == KIRILABILIR_KUTU)
                {
                    harita[merkezSatir + 1][merkezSutun] = BOS;
                    skor += 10;
                }
            }
        }
        // oyuncu patlamaya değdi mi
        if (patlamaVar && oyuncuHayatta)
        {
            float farkX = abs(oyuncuKonum.x - bombaKonum.x);
            float farkY = abs(oyuncuKonum.y - bombaKonum.y);

            // orta
            if (farkX < kare_boyutu / 2.f &&
                farkY < kare_boyutu / 2.f)
            {
                oyuncuHayatta = false;
                olumSaat.restart();
            }

            // sağ
            if (farkX < kare_boyutu * 1.5f &&
                farkY < kare_boyutu / 2.f)
            {
                oyuncuHayatta = false;
                olumSaat.restart();
            }

            // üst-alt
            if (farkY < kare_boyutu * 1.5f &&
                farkX < kare_boyutu / 2.f)
            {
                oyuncuHayatta = false;
                olumSaat.restart();
            }
        }
        pencere.setTitle("Bomberman | Skor: " + std::to_string(skor));
        pencere.clear();
        // menü ekranı
        if (!oyunBasladi)
        {
            pencere.display();
            continue;
        }

        // harita
        for (unsigned int i = 0; i < satir_sayisi; ++i) {
            for (unsigned int j = 0; j < sutun_sayisi; ++j) {
                kare.setPosition(sf::Vector2f(j * kare_boyutu, i * kare_boyutu));

                if (harita[i][j] == KIRILAMAZ_DUVAR)
                    kare.setFillColor(sf::Color(100, 100, 100)); // gri
                else if (harita[i][j] == KIRILABILIR_KUTU)
                    kare.setFillColor(sf::Color(200, 100, 50));  // kahverengi
                else
                    kare.setFillColor(sf::Color(34, 139, 34));   // yeţil

                pencere.draw(kare);
            }
        }

        // oyuncuyu çiz
        pencere.draw(oyuncu);
        dusman.setPosition(dusmanKonum);

        pencere.draw(dusman);
        // bombayı çiz
        if (bombaVar)
        {
            bomba.setPosition(bombaKonum);
            pencere.draw(bomba);
        }
        // patlama çiz
        if (patlamaVar)
        {
            // orta
            patlama.setPosition(sf::Vector2f(
                bombaKonum.x - kare_boyutu / 2.f,
                bombaKonum.y - kare_boyutu / 2.f
            ));

            pencere.draw(patlama);

            // sağ
            patlama.setPosition(sf::Vector2f(
                bombaKonum.x + kare_boyutu / 2.f,
                bombaKonum.y - kare_boyutu / 2.f
            ));

            pencere.draw(patlama);

            // sol
            patlama.setPosition(sf::Vector2f(
                bombaKonum.x - kare_boyutu * 1.5f,
                bombaKonum.y - kare_boyutu / 2.f
            ));

            pencere.draw(patlama);

            // üst
            patlama.setPosition(sf::Vector2f(
                bombaKonum.x - kare_boyutu / 2.f,
                bombaKonum.y - kare_boyutu * 1.5f
            ));

            pencere.draw(patlama);

            // alt
            patlama.setPosition(sf::Vector2f(
                bombaKonum.x - kare_boyutu / 2.f,
                bombaKonum.y + kare_boyutu / 2.f
            ));

            pencere.draw(patlama);
        }

        pencere.display();
    }

    return 0;
}