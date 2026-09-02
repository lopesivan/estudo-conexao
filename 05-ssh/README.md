# meu-projeto-ssh

Exemplos em C++ usando libssh (via Conan 2.x) para conectar em um host remoto,
criar um `test.txt` com a hora da conexão e desconectar.

## Estrutura

```
meu-projeto-ssh/
├── conanfile.py
├── CMakeLists.txt
├── README.md
└── src/
    ├── ssh_common.h
    ├── ssh_common.cpp
    ├── connect_password.cpp
    └── connect_sshconfig.cpp
```

## Binários gerados

- **connect_password** — conecta em `192.168.2.43` com usuário/senha
  hardcoded (`ivan` / `verde20`).
- **connect_sshconfig** — conecta usando o alias `dev` já configurado em
  `~/.ssh/config`, autenticando por chave pública (`IdentityFile`).

Ambos executam no host remoto:

```bash
echo "Conexao em: $(date '+%Y-%m-%d %H:%M:%S')" > ~/test.txt
```

e em seguida desconectam.

## Build

```bash
conan install . --output-folder=build --build=missing
cmake -B build -DCMAKE_TOOLCHAIN_FILE=build/build/Release/generators/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build

ou ...

cmake --preset default -DCMAKE_TOOLCHAIN_FILE=build/build/Release/generators/conan_toolchain.cmake -DCMAKE_BUILD_TYPE=Release
cmake --build build --target run-password
cmake --build build --target run-sshconfig

```

## Executar

```bash
./build/connect_password
./build/connect_sshconfig
```

## Requisitos

- Conan 2.x
- CMake >= 3.15
- Compilador C++17 (GCC/Clang)
- libssh 0.12.0 (resolvido automaticamente pelo Conan)

## Observações

- `configure_insecure_host_check` apenas reduz a verbosidade de log da
  sessão; a verificação de `known_hosts` do libssh continua ativa por
  padrão. Se o fingerprint do host mudar, `ssh_connect` falhará até o
  `known_hosts` ser atualizado manualmente.
- O exemplo `connect_password` tem a senha em texto plano no código — use
  apenas em ambiente de teste/rede local. Para uso real, prefira o modelo de
  `connect_sshconfig` (chave pública via `~/.ssh/config`).

