# 🖱️ SuppaClicker V7 - Advanced Hybrid Macro

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Language](https://img.shields.io/badge/language-C-orange.svg)
![Platform](https://img.shields.io/badge/platform-Windows-lightgrey.svg)

**SuppaClicker** é um utilitário de automação de entrada de baixo nível, desenvolvido em C puro e focado em portabilidade, performance e furtividade. Diferente de scripts convencionais, ele utiliza a API nativa do Windows (`SendInput`) e segue rigorosos princípios de desenvolvimento para garantir uma execução estável e eficiente.

> *"It's not a bug, it's a feature of the world line."* — **SuppaHackaD**

---

## ✨ Funcionalidades

* **⚡ Motor Ultra-Rápido:** Lógica de *Delta Timing* (sem bloqueios de `Sleep`), garantindo que o programa responda instantaneamente aos comandos.
* **📂 Gerenciamento de Perfis:** Salva e carrega configurações em arquivos `.cfg`.
* **🛡️ Anti-Cheat Aware (Jitter):** Algoritmo de variação aleatória de delay para simular o comportamento humano e dificultar a detecção estatística.
* **🔄 Modos Híbridos:** Escolha entre modo **Toggle** (Ligar/Desligar) ou **Hold** (Segurar para clicar).
* **🔊 Feedback Auditivo:** Beeps de sistema em diferentes frequências para indicar o estado do software sem precisar olhar para a tela.

---

## 🛠️ Princípios de Desenvolvimento (NASA Habits)

Este projeto foi refatorado seguindo diretrizes de segurança e confiabilidade inspiradas no **JPL (Jet Propulsion Laboratory)** da NASA:

1.  **Sem Alocação Dinâmica:** Memória estática e previsível para evitar *memory leaks*.
2.  **Funções Modulares:** Cada módulo tem uma responsabilidade única.
3.  **Controle de Fluxo Determinístico:** Loops otimizados que não travam a leitura de inputs de sistema.
4.  **Zero Variáveis Globais:** Integridade de dados mantida através de structs bem definidas.



---

## 🚀 Como Compilar

Certifique-se de ter o **GCC (MinGW/WinLibs)** instalado em seu PATH.

1.  **Prepare o recurso (Ícone):**
    ```bash
    windres resource.rc -o resource.o
    ```
2.  **Compile o binário:**
    ```bash
    gcc main.c resource.o -o SuppaClicker.exe -static
    ```

---

## 📖 Como Usar

1.  Execute o `SuppaClicker.exe`.
2.  Crie um novo perfil ou carregue um existente.
3.  **Comandos Globais:**
    * **F6:** Interrompe a execução e volta ao menu principal.
    * **F7:** Encerra o processo imediatamente (Kill-Switch).

---

**El Psy Kongroo.**
