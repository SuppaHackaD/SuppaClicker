#include <windows.h>
#include <stdio.h>
#include <stdbool.h>
#include <time.h>
#include <dirent.h>


typedef struct {
    char nome_perfil[64];
    int delay_ms;
    int tecla_ativacao;
    int modo_toggle;
    int jitter;
    int usar_som;
} Config;

// --- UTILITÁRIOS ---

void sinalSonoro(int freq, int duracao, int habilitado) {
    if (habilitado) Beep(freq, duracao);
}

void desenharStatus(Config cfg, bool ativo) {
    // \033[H volta o cursor pro topo, \033[J limpa o resto da tela
    printf("\033[H\033[J"); 
    printf("=== MODO DE EXECUCAO ===\n");
    printf("Perfil: %s | Tecla ID: %d\n", cfg.nome_perfil, cfg.tecla_ativacao);
    printf("Status: %s\n", ativo ? "[ LIGADO ]" : "[ AGUARDANDO ]");
    printf("--------------------------\n");
    printf("[F6] Menu Principal | [F7] Sair do Programa\n");
}

// --- ARQUIVOS ---

void salvar_config_txt(Config c) {
    char filename[128];
    sprintf(filename, "%s.cfg", c.nome_perfil);
    FILE *f = fopen(filename, "w");
    if (f) {
        fprintf(f, "delay=%d\ntecla=%d\ntoggle=%d\njitter=%d\nsom=%d", 
                c.delay_ms, c.tecla_ativacao, c.modo_toggle, c.jitter, c.usar_som);
        fclose(f);
    }
}

Config carregar_config_txt(char* filename) {
    Config c;
    memset(c.nome_perfil, 0, 64);
    strncpy(c.nome_perfil, filename, strlen(filename) - 4);
    FILE *f = fopen(filename, "r");
    if (f) {
        fscanf(f, "delay=%d\ntecla=%d\ntoggle=%d\njitter=%d\nsom=%d", 
               &c.delay_ms, &c.tecla_ativacao, &c.modo_toggle, &c.jitter, &c.usar_som);
        fclose(f);
    }
    return c;
}

int listar_configs(char nomes[10][128]) {
    DIR *d; struct dirent *dir; int count = 0;
    d = opendir(".");
    if (d) {
        while ((dir = readdir(d)) != NULL && count < 10) {
            if (strstr(dir->d_name, ".cfg")) {
                strcpy(nomes[count], dir->d_name);
                count++;
            }
        }
        closedir(d);
    }
    return count;
}

// --- INPUTS ---

int capturar_tecla_limpo() {
    printf("\n[SISTEMA] Solte todas as teclas...");
    while (1) {
        bool pressionada = false;
        for (int i = 8; i <= 255; i++) {
            if (GetAsyncKeyState(i) & 0x8000) { pressionada = true; break; }
        }
        if (!pressionada) break;
        Sleep(10);
    }
    printf("\n[SISTEMA] Pressione a tecla de ativacao agora...");
    Beep(1000, 50);
    while (1) {
        for (int i = 8; i <= 255; i++) {
            if (GetAsyncKeyState(i) & 0x8000) {
                if (i == VK_RETURN || i == VK_LBUTTON || i == VK_F7 || i == VK_F6) continue;
                Beep(1200, 100);
                return i;
            }
        }
        Sleep(10);
    }
}

// --- CORE ---

void loop_execucao(Config cfg) {
    system("cls");
    desenharStatus(cfg, false);
    bool ativo = false;
    bool travado = false;
    DWORD ultimo_clique = GetTickCount();

    while (1) {
        if (GetAsyncKeyState(VK_F6) & 0x8000) {
            sinalSonoro(600, 200, cfg.usar_som);
            return; 
        }
        if (GetAsyncKeyState(VK_F7) & 0x8000) exit(0);

        bool pressionada = GetAsyncKeyState(cfg.tecla_ativacao) & 0x8000;

        if (cfg.modo_toggle) {
            if (pressionada && !travado) {
                ativo = !ativo;
                sinalSonoro(ativo ? 800 : 400, 100, cfg.usar_som);
                desenharStatus(cfg, ativo);
                travado = true;
            } else if (!pressionada) travado = false;
        } else {
            if (pressionada != ativo) {
                ativo = pressionada;
                desenharStatus(cfg, ativo);
            }
        }

        if (ativo) {
            DWORD tempo_atual = GetTickCount();
            int d = cfg.delay_ms;
            if (cfg.jitter) d += (rand() % 30) - 15;
            
            if (tempo_atual - ultimo_clique >= (DWORD)(d < 1 ? 1 : d)) {
                INPUT in = {0};
                in.type = INPUT_MOUSE;
                in.mi.dwFlags = MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_LEFTUP;
                SendInput(1, &in, sizeof(INPUT));
                ultimo_clique = tempo_atual;
            }
        }
        Sleep(1);
    }
}

int main() {
    SetConsoleTitle("SuppaClicker");
    srand((unsigned int)time(NULL));
    int op;
    while (1) {
        system("cls");
        printf("=== SuppaClicker ===\n");
        printf("1. Criar Novo Perfil\n2. Carregar Perfil Existente\n3. Sair\nEscolha: ");
        if (scanf("%d", &op) != 1) { fflush(stdin); continue; }
        if (op == 1) {
            Config nc;
            printf("Nome do perfil: "); scanf("%s", nc.nome_perfil);
            printf("Delay (ms): "); scanf("%d", &nc.delay_ms);
            printf("Modo (1:Toggle, 0:Hold): "); scanf("%d", &nc.modo_toggle);
            printf("Jitter (1:Sim, 0:Nao): "); scanf("%d", &nc.jitter);
            printf("Som (1:Sim, 0:Nao): "); scanf("%d", &nc.usar_som);
            nc.tecla_ativacao = capturar_tecla_limpo();
            salvar_config_txt(nc);
            loop_execucao(nc);
        } 
        else if (op == 2) {
            char lista[10][128];
            int total = listar_configs(lista);
            if (total == 0) { printf("Nenhum .cfg encontrado!\n"); Sleep(1000); continue; }
            printf("\nPerfis:\n");
            for (int i = 0; i < total; i++) printf("%d. %s\n", i + 1, lista[i]);
            int sel; printf("\nEscolha: "); scanf("%d", &sel);
            if (sel > 0 && sel <= total) {
                Config selecionada = carregar_config_txt(lista[sel - 1]);
                loop_execucao(selecionada);
            }
        } 
        else if (op == 3) break;
    }
    return 0;
}