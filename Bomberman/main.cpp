
#include <SFML/Graphics.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <optional>
#include <cmath>
#include <ctime>
#include <string>
#include <iostream>
#include <vector>

using namespace std;

// Harita ayarlari
const unsigned int satir_sayisi = 9;
const unsigned int sutun_sayisi = 13;
const float kare_boyutu = 64.f;

enum HucreTipi
{
    BOS = 0,
    KIRILAMAZ_DUVAR = 1,
    KIRILABILIR_KUTU = 2
};

int main()
{
    srand(time(NULL));
    // pencere
    sf::RenderWindow pencere(
        sf::VideoMode(
            sf::Vector2u(
                sutun_sayisi * kare_boyutu,
                satir_sayisi * kare_boyutu
            )
        ),
        "Bomberman"
    );

    pencere.setFramerateLimit(60);

    // FONT
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        cout << "Font yuklenemedi!";
    }

    // BASLIK
    sf::Text baslik(font);
    baslik.setString("BOMBERMAN");
    baslik.setCharacterSize(60);
    baslik.setFillColor(sf::Color::Yellow);
    baslik.setStyle(sf::Text::Bold);
    baslik.setPosition(sf::Vector2f(180.f, 100.f));

    // KOLAY
    sf::Text kolayYazi(font);
    kolayYazi.setString("1 - KOLAY");
    kolayYazi.setCharacterSize(35);
    kolayYazi.setFillColor(sf::Color::Green);
    kolayYazi.setPosition(sf::Vector2f(220.f, 260.f));

    // ORTA
    sf::Text ortaYazi(font);
    ortaYazi.setString("2 - ORTA");
    ortaYazi.setCharacterSize(35);
    ortaYazi.setFillColor(sf::Color::Yellow);
    ortaYazi.setPosition(sf::Vector2f(220.f, 330.f));

    // ZOR
    sf::Text zorYazi(font);
    zorYazi.setString("3 - ZOR");
    zorYazi.setCharacterSize(35);
    zorYazi.setFillColor(sf::Color::Red);
    zorYazi.setPosition(sf::Vector2f(220.f, 400.f));

    // HARITA
    int harita[satir_sayisi][sutun_sayisi] =
    {
        {0,0,0,2,2,0,2,0,2,2,0,0,0},
        {0,1,2,1,2,1,0,1,2,1,2,1,0},
        {2,2,2,2,0,2,2,2,0,2,2,2,2},
        {0,1,2,1,2,1,2,1,2,1,2,1,0},
        {2,0,2,0,2,2,0,2,2,0,2,0,2},
        {0,1,2,1,2,1,2,1,2,1,2,1,0},
        {2,2,2,2,0,2,2,2,0,2,2,2,2},
        {0,1,2,1,2,1,0,1,2,1,2,1,0},
        {0,0,0,2,2,0,2,0,2,2,0,0,0}
    };

    // kare
    sf::RectangleShape kare(sf::Vector2f(kare_boyutu, kare_boyutu));
    kare.setOutlineThickness(-1.f);
    kare.setOutlineColor(sf::Color(50, 50, 50));

    // oyuncu
    sf::CircleShape oyuncu(kare_boyutu / 2.5f);
    oyuncu.setFillColor(sf::Color::Blue);
    oyuncu.setOrigin(sf::Vector2f(oyuncu.getRadius(), oyuncu.getRadius()));
    sf::Vector2f oyuncuKonum(kare_boyutu / 2.f, kare_boyutu / 2.f);
    float hiz = 4.f;

    // dusman
    sf::CircleShape dusman(kare_boyutu / 2.5f);
    dusman.setFillColor(sf::Color::Red);
    dusman.setOrigin(sf::Vector2f(dusman.getRadius(), dusman.getRadius()));
    sf::Vector2f dusmanKonum(11 * kare_boyutu + kare_boyutu / 2.f, 8 * kare_boyutu + kare_boyutu / 2.f);
    float dusmanHiz = 1.5f;
    int yonX = -1;
    int yonY = 0;

    // durumlar
    bool oyuncuHayatta = true;
    bool oyunBasladi = false;
    int skor = 0;

    // olum zamani
    sf::Clock olumSaat;

    // bomba
    sf::CircleShape bomba(kare_boyutu / 4.f);
    bomba.setFillColor(sf::Color::Black);
    bomba.setOrigin(sf::Vector2f(bomba.getRadius(), bomba.getRadius()));
    bool bombaVar = false;
    sf::Vector2f bombaKonum;
    sf::Clock bombaSaat;

    // patlama
    bool patlamaVar = false;
    sf::Clock patlamaSaat;
    sf::RectangleShape patlama(sf::Vector2f(kare_boyutu, kare_boyutu));
    patlama.setFillColor(sf::Color::Yellow);

    
    std::vector<sf::Vector2i> patlamaHucreleri;

    // OYUN DONGUSU
    while (pencere.isOpen())
    {
        while (const std::optional<sf::Event> olay = pencere.pollEvent())
        {
            if (olay->is<sf::Event::Closed>())
            {
                pencere.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1))
        {
            oyunBasladi = true;
            dusmanHiz = 1.5f;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2))
        {
            oyunBasladi = true;
            dusmanHiz = 2.5f;
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3))
        {
            oyunBasladi = true;
            dusmanHiz = 4.f;
        }

        // MENU
        if (!oyunBasladi)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num1))
            {
                oyunBasladi = true;
                dusmanHiz = 1.5f;
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num2))
            {
                oyunBasladi = true;
                dusmanHiz = 2.5f;
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Num3))
            {
                oyunBasladi = true;
                dusmanHiz = 4.f;
            }
        }

        // oyuncu hareket
        sf::Vector2f yeniKonum = oyuncuKonum;

        if (oyunBasladi && oyuncuHayatta)
        {
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
                yeniKonum.y -= hiz;

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
                yeniKonum.y += hiz;

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
                yeniKonum.x -= hiz;

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
                yeniKonum.x += hiz;
        }

        int sutun = static_cast<int>(yeniKonum.x / kare_boyutu);
        int satir = static_cast<int>(yeniKonum.y / kare_boyutu);

        if (satir >= 0 && satir < satir_sayisi && sutun >= 0 && sutun < sutun_sayisi)
        {
            if (harita[satir][sutun] == BOS)
            {
                oyuncuKonum = yeniKonum;
            }
        }

        oyuncu.setPosition(oyuncuKonum);

        // dusman hareket
        sf::Vector2f yeniDusmanKonum = dusmanKonum;

        yeniDusmanKonum.x += yonX * dusmanHiz;
        yeniDusmanKonum.y += yonY * dusmanHiz;

        // Çarpışmayı düşmanın merkezine göre değil, ilerlediği yöndeki uç kısmına (yarıçap) göre hesapla
        float yariCap = dusman.getRadius();
        float kontrolX = yeniDusmanKonum.x + (yonX * yariCap);
        float kontrolY = yeniDusmanKonum.y + (yonY * yariCap);

        int dusmanSutun = static_cast<int>(kontrolX / kare_boyutu);
        int dusmanSatir = static_cast<int>(kontrolY / kare_boyutu);

        
        if (dusmanSatir >= 0 && dusmanSatir < satir_sayisi &&
            dusmanSutun >= 0 && dusmanSutun < sutun_sayisi &&
            harita[dusmanSatir][dusmanSutun] == BOS)
        {
            dusmanKonum = yeniDusmanKonum; 
        }
        else
        {
            // Duvara çarptı veya harita dışına çıkmaya çalıştı! Hemen yeni bir yön seç.
            int rastgele = rand() % 4;

            if (rastgele == 0) { yonX = 1; yonY = 0; }       // Sağ
            else if (rastgele == 1) { yonX = -1; yonY = 0; } // Sol
            else if (rastgele == 2) { yonX = 0; yonY = 1; }  // Aşağı
            else if (rastgele == 3) { yonX = 0; yonY = -1; } // Yukarı
        }

        dusman.setPosition(dusmanKonum);

        // bomba bırak
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
        {
            if (!bombaVar && !patlamaVar)
            {
                int bombaSatir = static_cast<int>(oyuncuKonum.y / kare_boyutu);
                int bombaSutun = static_cast<int>(oyuncuKonum.x / kare_boyutu);

                bombaKonum.x = bombaSutun * kare_boyutu + kare_boyutu / 2.f;
                bombaKonum.y = bombaSatir * kare_boyutu + kare_boyutu / 2.f;

                bombaVar = true;
                bombaSaat.restart();
            }
        }

        // Bomba patlama ve kutu kırma mantığı
        if (bombaVar)
        {
            if (bombaSaat.getElapsedTime().asSeconds() >= 3.f)
            {
                bombaVar = false;
                patlamaVar = true;
                patlamaSaat.restart();

               
                patlamaHucreleri.clear();

                int merkezSatir = static_cast<int>(bombaKonum.y / kare_boyutu);
                int merkezSutun = static_cast<int>(bombaKonum.x / kare_boyutu);

                
                patlamaHucreleri.push_back(sf::Vector2i(merkezSutun, merkezSatir));

                
                int yonler[4][2] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };

                for (int i = 0; i < 4; i++)
                {
                    for (int mesafe = 1; mesafe <= 2; mesafe++) 
                    {
                        int kontrolSutun = merkezSutun + (yonler[i][0] * mesafe);
                        int kontrolSatir = merkezSatir + (yonler[i][1] * mesafe);

                        
                        if (kontrolSutun >= 0 && kontrolSutun < sutun_sayisi &&
                            kontrolSatir >= 0 && kontrolSatir < satir_sayisi)
                        {
                            
                            if (harita[kontrolSatir][kontrolSutun] == KIRILAMAZ_DUVAR)
                            {
                                break;
                            }
                            
                            else if (harita[kontrolSatir][kontrolSutun] == KIRILABILIR_KUTU)
                            {
                                patlamaHucreleri.push_back(sf::Vector2i(kontrolSutun, kontrolSatir));
                                harita[kontrolSatir][kontrolSutun] = BOS;
                                skor += 10;
                                break; 
                            }
                            
                            else if (harita[kontrolSatir][kontrolSutun] == BOS)
                            {
                                patlamaHucreleri.push_back(sf::Vector2i(kontrolSutun, kontrolSatir));
                            }
                        }
                    }
                }
            }
        }

        if (patlamaVar && oyuncuHayatta)
        {
            
            int oyuncuSutun = static_cast<int>(oyuncuKonum.x / kare_boyutu);
            int oyuncuSatir = static_cast<int>(oyuncuKonum.y / kare_boyutu);

            
            for (const auto& hucre : patlamaHucreleri)
            {
                
                if (oyuncuSutun == hucre.x && oyuncuSatir == hucre.y)
                {
                    oyuncuHayatta = false;
                    olumSaat.restart();
                    break; // Oyuncu öldüğü için diğer hücrelere bakmaya gerek yok
                }
            }
        }
        if (!oyuncuHayatta)
        {
            oyuncu.setFillColor(sf::Color::Red);

            if (olumSaat.getElapsedTime().asSeconds() >= 2.f)
            {
                // Her şeyi sıfırla ve menüye dön
                oyunBasladi = false;
                oyuncuHayatta = true;
                skor = 0;
                bombaVar = false;
                patlamaVar = false;
                oyuncuKonum = sf::Vector2f(kare_boyutu / 2.f, kare_boyutu / 2.f);
                dusmanKonum = sf::Vector2f(10 * kare_boyutu + kare_boyutu / 2.f, 8 * kare_boyutu + kare_boyutu / 2.f);
       
                int baslangicHaritasi[satir_sayisi][sutun_sayisi] = {
                    {0,0,0,2,2,0,2,0,2,2,0,0,0},
                    {0,1,2,1,2,1,0,1,2,1,2,1,0},
                    {2,2,2,2,0,2,2,2,0,2,2,2,2},
                    {0,1,2,1,2,1,2,1,2,1,2,1,0},
                    {2,0,2,0,2,2,0,2,2,0,2,0,2},
                    {0,1,2,1,2,1,2,1,2,1,2,1,0},
                    {2,2,2,2,0,2,2,2,0,2,2,2,2},
                    {0,1,2,1,2,1,0,1,2,1,2,1,0},
                    {0,0,0,2,2,0,2,0,2,2,0,0,0}
                };

                for (unsigned int i = 0; i < satir_sayisi; i++) {
                    for (unsigned int j = 0; j < sutun_sayisi; j++) {
                        harita[i][j] = baslangicHaritasi[i][j];
                    }
                }
            }
        }
        else
        {
            oyuncu.setFillColor(sf::Color::Blue);
        }

        // baslik
        pencere.setTitle(
            "Bomberman | Skor: " + to_string(skor)
        );

        
        pencere.clear();

        // MENU 
        if (!oyunBasladi)
        {
            pencere.clear(sf::Color(20, 20, 20));

            pencere.draw(baslik);
            pencere.draw(kolayYazi);
            pencere.draw(ortaYazi);
            pencere.draw(zorYazi);

            pencere.display();

            continue;
        }

        // harita çiz
        for (unsigned int i = 0; i < satir_sayisi; i++)
        {
            for (unsigned int j = 0; j < sutun_sayisi; j++)
            {
                kare.setPosition(
                    sf::Vector2f(
                        j * kare_boyutu,
                        i * kare_boyutu
                    )
                );

                if (harita[i][j] == KIRILAMAZ_DUVAR)
                {
                    kare.setFillColor(sf::Color(100, 100, 100));
                }
                else if (harita[i][j] == KIRILABILIR_KUTU)
                {
                    kare.setFillColor(sf::Color(200, 100, 50));
                }
                else
                {
                    kare.setFillColor(sf::Color(34, 139, 34));
                }

                pencere.draw(kare);
            }
        }

        // çizimler
        pencere.draw(oyuncu);
        pencere.draw(dusman);

        if (bombaVar)
        {
            bomba.setPosition(bombaKonum);
            pencere.draw(bomba);
        }

        
        if (patlamaVar)
        {
            for (const auto& hucre : patlamaHucreleri)
            {
                patlama.setPosition(
                    sf::Vector2f(
                        hucre.x * kare_boyutu,
                        hucre.y * kare_boyutu
                    )
                );
                pencere.draw(patlama);
            }
        }

        pencere.display();
    }

    return 0;
}