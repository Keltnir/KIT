#include <SFML/Graphics.hpp>
#include <string>
#include <sstream>
#include <iostream>

// Функция для проверки типа треугольника
sf::String checkTriangle(unsigned long long int a, unsigned long long int b, unsigned long long int c) {
	// Проверка на положительные числа
	if (a <= 0 || b <= 0 || c <= 0) {
		return L"Ошибка: Стороны должны быть положительными числами";
	}

	// Проверка существования треугольника
	if (a + b <= c || a + c <= b || b + c <= a) {
		return L"Ошибка: Треугольник не существует";
	}

	// Определение типа треугольника
	if (a == b && b == c) {
		return L"Треугольник равносторонний";
	}
	else if (a == b || a == c || b == c) {
		return L"Треугольник равнобедренный";
	}
	else {
		return L"Треугольник разносторонний";
	}
}

int main() {
	// Создание окна
	sf::RenderWindow window(sf::VideoMode({ 600, 300 }), L"Определитель треугольника");

	// Шрифт
	sf::Font font;
	font.openFromFile("Roboto.ttf");

	// Текстовые метки
	sf::Text label1(font, L"Сторона A:", 20);
	label1.setPosition({ 20.f, 20.f });
	label1.setFillColor(sf::Color::Black);

	sf::Text label2(font, L"Сторона B:", 20);
	label2.setPosition({ 20.f, 70.f });
	label2.setFillColor(sf::Color::Black);

	sf::Text label3(font, L"Сторона C:", 20);
	label3.setPosition({ 20.f, 120.f });
	label3.setFillColor(sf::Color::Black);

	// Поля ввода
	sf::RectangleShape inputBox1(sf::Vector2f(300, 30));
	inputBox1.setPosition({ 150.f, 20.f });
	inputBox1.setFillColor(sf::Color::White);
	inputBox1.setOutlineThickness(2);
	inputBox1.setOutlineColor(sf::Color::Black);

	sf::RectangleShape inputBox2(sf::Vector2f(300, 30));
	inputBox2.setPosition({ 150.f, 70.f });
	inputBox2.setFillColor(sf::Color::White);
	inputBox2.setOutlineThickness(2);
	inputBox2.setOutlineColor(sf::Color::Black);

	sf::RectangleShape inputBox3(sf::Vector2f(300, 30));
	inputBox3.setPosition({ 150.f, 120.f });
	inputBox3.setFillColor(sf::Color::White);
	inputBox3.setOutlineThickness(2);
	inputBox3.setOutlineColor(sf::Color::Black);

	// Текст в полях ввода
	sf::Text inputText1(font, "", 20);
	inputText1.setPosition({ 155.f, 22.f });
	inputText1.setFillColor(sf::Color::Black);

	sf::Text inputText2(font, "", 20);
	inputText2.setPosition({ 155.f, 72.f });
	inputText2.setFillColor(sf::Color::Black);

	sf::Text inputText3(font, "", 20);
	inputText3.setPosition({ 155.f, 122.f });
	inputText3.setFillColor(sf::Color::Black);

	// Кнопка
	sf::RectangleShape button(sf::Vector2f(120, 40));
	button.setPosition({ 140.f, 170.f });
	button.setFillColor(sf::Color::Green);
	button.setOutlineThickness(2);
	button.setOutlineColor(sf::Color::Black);

	sf::Text buttonText(font, L"Проверить", 20);
	buttonText.setPosition({ 155.f, 180.f });
	buttonText.setFillColor(sf::Color::Black);

	// Поле результата
	sf::Text resultText(font, "", 20);
	resultText.setPosition({ 20.f, 230.f });
	resultText.setFillColor(sf::Color::Blue);

	// Переменные для хранения ввода
	std::string input1 = "", input2 = "", input3 = "";
	int activeField = 0; // 0 - нет активного, 1 - поле1, 2 - поле2, 3 - поле3

	// Главный цикл
	while (window.isOpen()) {
		while (std::optional<sf::Event> event = window.pollEvent()) {
			if (event.has_value()) {
				// Закрытие окна
				if (event->is<sf::Event::Closed>()) {
					window.close();
				}

				// Обработка клика мыши
				if (auto* mousePressed = event->getIf<sf::Event::MouseButtonPressed>()) {
					if (mousePressed->button == sf::Mouse::Button::Left) {
						sf::Vector2f mousePos = window.mapPixelToCoords({ mousePressed->position.x, mousePressed->position.y });

						// Проверка клика по полям ввода
						if (inputBox1.getGlobalBounds().contains(mousePos)) {
							activeField = 1;
							inputBox1.setOutlineColor(sf::Color::Red);
							inputBox2.setOutlineColor(sf::Color::Black);
							inputBox3.setOutlineColor(sf::Color::Black);
						}
						else if (inputBox2.getGlobalBounds().contains(mousePos)) {
							activeField = 2;
							inputBox1.setOutlineColor(sf::Color::Black);
							inputBox2.setOutlineColor(sf::Color::Red);
							inputBox3.setOutlineColor(sf::Color::Black);
						}
						else if (inputBox3.getGlobalBounds().contains(mousePos)) {
							activeField = 3;
							inputBox1.setOutlineColor(sf::Color::Black);
							inputBox2.setOutlineColor(sf::Color::Black);
							inputBox3.setOutlineColor(sf::Color::Red);
						}
						else if (button.getGlobalBounds().contains(mousePos)) {
							// Обработка нажатия кнопки
							try {
								unsigned long long int a = std::stoull(input1);
								unsigned long long int b = std::stoull(input2);
								unsigned long long int c = std::stoull(input3);
								resultText.setString(checkTriangle(a, b, c));
							}
							catch (const std::out_of_range&) {
								resultText.setString(L"Ошибка: Слишком большие числа");
							}catch (const std::exception&) {
								resultText.setString(L"Ошибка: Введите целые числа");
							}
						}
						else {
							activeField = 0;
							inputBox1.setOutlineColor(sf::Color::Black);
							inputBox2.setOutlineColor(sf::Color::Black);
							inputBox3.setOutlineColor(sf::Color::Black);
						}
					}
				}

				// Обработка ввода текста
				if (auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
					if (activeField > 0) {
						if (textEntered->unicode == '\b') { // Backspace
							if (activeField == 1 && !input1.empty()) input1.pop_back();
							else if (activeField == 2 && !input2.empty()) input2.pop_back();
							else if (activeField == 3 && !input3.empty()) input3.pop_back();
						}
						else if (textEntered->unicode >= '0' && textEntered->unicode <= '9') {
							if (activeField == 1) input1 += static_cast<char>(textEntered->unicode);
							else if (activeField == 2) input2 += static_cast<char>(textEntered->unicode);
							else if (activeField == 3) input3 += static_cast<char>(textEntered->unicode);
						}

						// Обновление отображаемого текста
						inputText1.setString(input1);
						inputText2.setString(input2);
						inputText3.setString(input3);
					}
				}
			}
		}

		// Отрисовка
		window.clear(sf::Color(240, 240, 240)); // Светло-серый фон

		window.draw(label1);
		window.draw(label2);
		window.draw(label3);

		window.draw(inputBox1);
		window.draw(inputBox2);
		window.draw(inputBox3);

		window.draw(inputText1);
		window.draw(inputText2);
		window.draw(inputText3);

		window.draw(button);
		window.draw(buttonText);
		window.draw(resultText);

		window.display();
	}

	return 0;
}