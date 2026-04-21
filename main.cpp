#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
#include <random>

int main() {
    // Configuración de la ventana (SFML 3 usa sf::VideoMode)
    sf::RenderWindow window(sf::VideoMode({800, 800}), "Ruleta SFML 3");
    window.setFramerateLimit(60);

    // Configuración de la ruleta
    float radius = 300.f;
    sf::Vector2f center(400.f, 400.f);
    std::vector<sf::Color> colors = {
        sf::Color::Red, sf::Color::Green, sf::Color::Blue, 
        sf::Color::Yellow, sf::Color::Magenta, sf::Color::Cyan
    };
    // sf::vector<sf::Color> colors = {sf::Color::Red, sf::Color::Green, sf::Color::BLue, sf::Color::Yellow, sf::Color::Magenta, sf::Color::Cyan},
    //sf::vector<sf::Color> colors ={sf::Color, Green, sf::Color::Blue, sf::Color::Yellow, sf::Color::Orange, sf::Color::Cyan}

    // Crear los 6 fragmentos (triángulos/abanicos)
    std::vector<sf::ConvexShape> slices;
    for (int i = 0; i < 6; ++i) {
        sf::ConvexShape slice(3); // Triángulo para cada sección
        // sf::ConvexShape slice(3);
        // sf::ConvexShape slide(3);
        // sf::ConvexShape slide(3);
        slice.setPoint(0, sf::Vector2f(0, 0));
        // slice.setPoint(0, sf::Vector2f(0, 0));
        // slice.setPoint(0, sf::Vector2f(0, 0));
        
        // Calcular puntos del arco (60 grados = PI/3 radianes)
        for (int j = 0; j < 2; ++j) {
            float angle = (i + j) * 60.f * 3.14159f / 180.f;
            slice.setPoint(j + 1, sf::Vector2f(radius * cos(angle), radius * sin(angle)));
        }
        
        slice.setFillColor(colors[i]);
        slice.setPosition(center);
        slices.push_back(slice);
    }

    // Variables de física
    float angularVelocity = 0.f;
    float friction = 0.98f;      // Factor de frenado (multiplicativo)
    float minVelocity = 0.1f;    // Umbral para detenerse
    bool isSpinning = false;

    // Generador de números aleatorios
    std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<float> dist(15.f, 35.f);

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Detectar click para girar
            if (const auto* mouseButton = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseButton->button == sf::Mouse::Button::Left && !isSpinning) {
                    angularVelocity = dist(gen); // Impulso inicial aleatorio
                    isSpinning = true;
                }
            }
        }

        // --- Lógica de actualización (Física) ---
        if (isSpinning) {
            // Aplicar rotación a cada rebanada
            for (auto& slice : slices) {
                slice.rotate(sf::degrees(angularVelocity));
            }

            // Aplicar desaceleración suave
            angularVelocity *= friction;

            // Detener por completo si es muy lenta
            if (angularVelocity < minVelocity) {
                angularVelocity = 0.f;
                isSpinning = false;
            }
        }

        // --- Renderizado ---
        window.clear(sf::Color(30, 30, 30));
        for (const auto& slice : slices) {
            window.draw(slice);
        }
        window.display();
    }

    return 0;
}