# 📌 Projeto Pico Debug — Leitura do Sensor KY-033 via UART

Este projeto demonstra um exemplo simples e direto de **depuração via UART** utilizando o **Raspberry Pi Pico**. O objetivo é realizar a leitura digital do sensor óptico **KY-033 (Seguidor de Linha)** e imprimir seu estado no terminal serial, servindo como base para estudos de GPIO, UART e depuração.

---

## 🧩 Descrição Geral

O programa faz:

* Inicialização da UART trabalhando nos pinos GP0/GP1.
* Configuração de um pino GPIO como entrada para leitura do sensor KY-033.
* Leitura cíclica do estado do sensor.
* Impressão via UART indicando se a linha foi detectada ou não.

Esse projeto é ideal para testes iniciais com o KY-033 e demonstração da comunicação UART com ferramentas como **PuTTY**, **minicom**, **CoolTerm** ou o próprio **Serial Monitor** da Raspberry Pi.

---

## 🛠 Hardware Utilizado

* Raspberry Pi Pico (RP2040)
* Sensor KY-033
* Conexões:

  * **VCC → 3.3V**
  * **GND → GND**
  * **OUT → GPIO 15** (entrada digital)
  * UART via USB para depuração

---

## 🧾 Estrutura do Código (`main.c`)

O código realiza:

1. Configuração da UART usando `stdio_uart_init_full`.
2. Configuração do GPIO do sensor como entrada (`GPIO_IN`).
3. Loop infinito lendo o sensor.
4. Impressão da condição:

   * `Linha Detectada` → leitura igual a **0**.
   * `Sem Linha` → leitura igual a **1**.

---

## 🧱 Compilação e Build (CMake)

O projeto utiliza o **pico-sdk** e **CMake**.

### 1. Configure o SDK

Certifique-se de que o SDK está instalado e configurado corretamente.

Se o `pico_sdk_import.cmake` estiver na pasta acima, mantenha assim.

### 2. Gerar os arquivos de build

Crie uma pasta de build e compile:

```bash\mkdir build
cd build
cmake -G "Ninja" ..
ninja
```

### 3. Gravação

Após compilar, um arquivo `.uf2` será gerado na pasta build. Coloque o Pico em modo BOOTSEL e arraste o arquivo para ele.

---

## 📄 Sobre o CMakeLists.txt

O arquivo **CMakeLists.txt** faz:

* Define o padrão C e C++.
* Inicializa o pico-sdk.
* Cria o executável usando `main.c`.
* Ativa UART como saída padrão.
* Liga as bibliotecas necessárias: `pico_stdlib` e `hardware_uart`.
* Gera os artefatos UF2, bin e elf.

Trecho principal:

```cmake
add_executable(${PROJECT_NAME} main.c)
target_link_libraries(${PROJECT_NAME} pico_stdlib hardware_uart)
pico_enable_stdio_uart(${PROJECT_NAME} 1)
pico_enable_stdio_usb(${PROJECT_NAME} 0)
```

---

## ▶️ Execução

Abra o terminal serial:

* Baud Rate: **115200**
* 8N1 (padrão)

Você verá mensagens como:

```
Iniciando Debug do KY-033
Linha Detectada! (Valor: 0)
Sem Linha. (Valor: 1)
```

---

## 👥 Autores

Projeto desenvolvido por <a href="https://github.com/Brunis1108">Bruna Alves</a>, <a href="https://github.com/EderRenato">Eder Renato</a>, <a href="https://github.com/marifariasz">Mariana Farias</a> e <a href="https://github.com/Beroradin">Matheus Pereira</a>, como exemplo de depuração e leitura digital no RP2040.

---

