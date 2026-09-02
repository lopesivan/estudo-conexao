.PHONY: init configure build run clean

init: ## 📦 Instala dependências com o Conan
	PKG_CONFIG_PATH="/usr/lib/x86_64-linux-gnu/pkgconfig" \
		conan install . --output-folder=build --build=missing -s build_type=Release

configure: ## ⚙️  Configura o CMake com o preset gerado pelo Conan
	PKG_CONFIG_PATH="/usr/lib/x86_64-linux-gnu/pkgconfig" \
		cmake --preset conan-release

build: ## 🛠️  Compila o projeto usando o preset
	PKG_CONFIG_PATH="/usr/lib/x86_64-linux-gnu/pkgconfig" \
		cmake --build --preset conan-release

run: ## 🚀 Executa a aplicação
	ls build/build/Release/

connect_password:
	build/build/Release/connect_password

connect_sshconfig:
	build/build/Release/connect_sshconfig

clean: ## 🧹 Limpa os arquivos de build
	rm -rf build
