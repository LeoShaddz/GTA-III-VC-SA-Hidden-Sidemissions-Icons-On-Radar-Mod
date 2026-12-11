// GTASASideMissionIcons.asi - GTA San Andreas 1.0 US (PC, HOODLUM)
//
// Mostra no radar e no mapa do menu de pausa um icone onde comecam algumas atividades:
//
//   Cronometro: BMX Challenge (Los Santos), 3 Chiliad Challenges (Mt. Chiliad), NRG-500 Challenge (San Fierro)
//   Dinheiro:   Roboi's Food Mart (Los Santos), Hippy Shopper (San Fierro), Burger Shot (Las Venturas)   [missoes de Courier]
//   Nadador:    Beat the Clock (Triathlon): Santa Maria Beach (Los Santos) e Fisher's Lagoon (Las Venturas)
//
// Regras (nenhum icone aparece durante missoes da historia):
//   BMX Challenge ................. depois da missao "Big Smoke"
//   Roboi's Food Mart ............. depois da missao "Big Smoke"
//   NRG-500 Challenge ............. depois de "Are You Going to San Fierro?"
//   Hippy Shopper ................. depois de "Are You Going to San Fierro?"
//   Burger Shot ................... depois de "Fender Ketchup"
//   3 Chiliad Challenges .......... depois de "The Green Sabre" e so das 07:00 as 17:59 (relogio do jogo)
//   Beat the Clock ................ depois de "Yay Ka-Boom-Boom" e so no sabado e no domingo (relogio do jogo)
//   IgnoreRequirements=1 ignora todas essas condicoes (mas nunca mostra durante missoes).
//
// Como funciona: o mod troca o endereco chamado nos DOIS pontos que chamam CRadar::DrawBlips (0x575B44 = mapa do
// menu, 0x58AA2D = radar). Durante cada chamada coloca blips temporarios de coordenada nas ultimas vagas livres do
// array de blips do jogo e depois restaura as vagas; o jogo desenha o icone com a mesma matematica do radar
// (posicao, zoom, rotacao, borda). Nada fica salvo no savegame. Cada tipo de icone usa um id de sprite livre
// (que nenhum blip do jogo esteja usando naquele quadro) cuja textura, na tabela RadarBlipSprites (0xBAA250), e
// trocada pela nossa so durante a chamada. Os ids escolhidos desenham na camada de cima (3a passada).
//
// Variaveis de "missao completada" (ScriptSpace + offset em bytes, tiradas do main.scm do SA 1.0):
//   Big Smoke ($1792 >= 1), Are You Going to San Fierro? ($1964 >= 2), Fender Ketchup ($2388 >= 1),
//   The Green Sabre ($1832 >= 2), Yay Ka-Boom-Boom ($2180 >= 10); jogador em missao: $1636.
//
// Enderecos (gta_sa.exe 1.0 US):
//   0x588050 CRadar::DrawBlips (chamado em 0x575B44 e 0x58AA2D), 0xBA86F0 blips (175 x 0x28), 0xBAA250 RadarBlipSprites,
//   0xBA67A1 modo mapa, 0xA49960 ScriptSpace, 0xB70153 hora, 0xB70152 minuto, 0xB7014E dia da semana (1=domingo..7=sabado)
//   0x7ECEF0 RwStreamOpen, 0x7ECE20 RwStreamClose, 0x7ED2D0 RwStreamFindChunk, 0x804C30 RwTexDictionaryStreamRead,
//   0x7F39F0 RwTexDictionaryFindNamedTexture
//
// Compilar (x86, MSVC):  cl /nologo /O2 /MD /LD /W3 GTASASideMissionIcons.cpp /Fe:GTASASideMissionIcons.asi /link /DLL user32.lib

#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

static const DWORD VERSION_ADDR   = 0x0082457C;
static const DWORD VERSION_SA_1_0 = 0x94BF;

static const DWORD ADDR_DRAWBLIPS_CALL_MAP   = 0x00575B44;   // E8 rel32
static const DWORD ADDR_DRAWBLIPS_JMP_RADAR  = 0x0058AA2D;   // E9 rel32 (chamada final da funcao do radar)
static const DWORD ADDR_BLIPS         = 0x00BA86F0;
static const DWORD ADDR_SPRITE_TABLE  = 0x00BAA250;          // CSprite2d[64] (so o ponteiro da textura)
static const DWORD ADDR_MAPFLAG       = 0x00BA67A1;
static const DWORD ADDR_SCRIPTSPACE   = 0x00A49960;
static const DWORD ADDR_CLOCK_HOURS   = 0x00B70153;
static const DWORD ADDR_CLOCK_DAY     = 0x00B7014E;
static const DWORD ADDR_LEGEND_CALL   = 0x005761EB;   // E8: chama CRadar::DrawLegend(x, y, id) para cada linha da legenda
static const DWORD ADDR_LEGEND_LIST   = 0x00BA8318;   // short[175]: ids de sprite na legenda do mapa
static const DWORD ADDR_LEGEND_COUNT  = 0x00BA86B8;   // short: quantidade de linhas da legenda
static const DWORD ADDR_TEXT_GET      = 0x006A0050;   // CText::Get(const char* key) (thiscall, ret 4)
static const DWORD ADDR_RWSTREAMOPEN  = 0x007ECEF0;
static const DWORD ADDR_RWSTREAMCLOSE = 0x007ECE20;
static const DWORD ADDR_RWFINDCHUNK   = 0x007ED2D0;
static const DWORD ADDR_TXD_STREAMREAD = 0x00804C30;
static const DWORD ADDR_TXD_FINDTEX   = 0x007F39F0;

static const int BLIP_COUNT = 175;
static const int BLIP_SIZE  = 0x28;

// variaveis globais do script (offset em bytes dentro do ScriptSpace)
static const DWORD VAR_ONMISSION   = 1636;
static const DWORD VAR_INTRO       = 1792;   // Big Smoke:  >= 1
static const DWORD VAR_TRUTH       = 1964;   // Are You Going to San Fierro?: >= 2
static const DWORD VAR_CASINO      = 2388;   // Fender Ketchup: >= 1
static const DWORD VAR_LA1FIN      = 1832;   // The Green Sabre: >= 2
static const DWORD VAR_SYND        = 2180;   // Yay Ka-Boom-Boom: >= 10
// atividade completada pela primeira vez (!= 0)
static const DWORD DONE_BMX        = 11180;
static const DWORD DONE_NRG500     = 11184;
static const DWORD DONE_CHILIAD    = 7204;
static const DWORD DONE_TRIATHLON  = 7224;   // 1 = completou o triatlo alguma vez; bits 1 e 2 = curso de LS / de Fisher's Lagoon (gravados por este mod)
static const DWORD VAR_TRIA_COURSE = 7248;   // triathalon_selection: 1 = Santa Maria Beach (LS), 2 = Fisher's Lagoon (LV)
static const DWORD ADDR_PLAYER_MONEY    = 0x00B7CE50;
static const DWORD ADDR_ACTIVE_SCRIPTS  = 0x00A8B42C;   // CRunningScript*: +0 proximo, +8 nome[8]
static const DWORD DONE_COURIER_LA = 7968;   // Roboi's Food Mart
static const DWORD DONE_COURIER_SF = 7976;   // Hippy Shopper
static const DWORD DONE_COURIER_LV = 7972;   // Burger Shot

enum IconId { ICON_STOPWATCH = 0, ICON_CASH = 1, ICON_SWIM = 2, ICON_COUNT = 3 };
enum Rule   { RULE_NONE = 0, RULE_CHILIAD_HOURS = 1, RULE_WEEKEND = 2 };

struct Place
{
    const char* name;
    const char* key;      // chave no .ini: Show_<key>
    float x, y;
    int   enabled;
    int   icon;
    DWORD gateVar;        // variavel do script que precisa ser >= gateMin
    int   gateMin;
    int   rule;           // regra de horario / dia
    DWORD doneVar;        // variavel do script != 0 quando a atividade ja foi completada
    DWORD doneMask;       // 0 = basta doneVar != 0; senao (doneVar & doneMask) == doneMask
};

static Place g_places[] =
{
    { "BMX Challenge",              "BMXChallenge",      1946.0896f, -1380.7202f, 1, ICON_STOPWATCH, VAR_INTRO,  1,  RULE_NONE, DONE_BMX, 0 },
    { "3 Chiliad Challenges",       "ChiliadChallenges", -2309.23f,  -1651.22f,   1, ICON_STOPWATCH, VAR_LA1FIN, 2,  RULE_CHILIAD_HOURS, DONE_CHILIAD, 0 },
    { "NRG-500 Challenge",          "NRG500Challenge",   -1696.5312f,   77.7192f, 1, ICON_STOPWATCH, VAR_TRUTH,  2,  RULE_NONE, DONE_NRG500, 0 },
    { "Roboi's Food Mart",          "RoboisFoodMart",     1359.45f,  -1755.00f,   1, ICON_CASH,      VAR_INTRO,  1,  RULE_NONE, DONE_COURIER_LA, 0 },
    { "Hippy Shopper",              "HippyShopper",      -2590.44f,     73.21f,   1, ICON_CASH,      VAR_TRUTH,  2,  RULE_NONE, DONE_COURIER_SF, 0 },
    { "Burger Shot",                "BurgerShot",         1887.79f,   2087.39f,   1, ICON_CASH,      VAR_CASINO, 1,  RULE_NONE, DONE_COURIER_LV, 0 },
    { "Beat the Clock (Los Santos)",  "BeatTheClockLS",    181.0f,    -1878.0f,    1, ICON_SWIM,      VAR_SYND,   10, RULE_WEEKEND, DONE_TRIATHLON, 0x6 },
    { "Beat the Clock (Fisher's Lagoon)", "BeatTheClockLV", 2135.4319f,  -67.9555f, 1, ICON_SWIM,      VAR_SYND,   10, RULE_WEEKEND, DONE_TRIATHLON, 0x6 },
};
static const int PLACE_COUNT = (int)(sizeof(g_places) / sizeof(g_places[0]));

// ---------------------------------------------------------------- config / log
struct Config
{
    int  enabled;
    int  hideOnMission;
    int  edgeMode;
    int  ignoreRequirements;
    int  hideCompleted;
    int  legend;
    char legendName[ICON_COUNT][48];      // o texto do SA e de 8 bits (nao wchar_t como no VC)
    int  chiliadStartHour;   // inclusive
    int  chiliadEndHour;     // exclusive
    int  log;
    char txdFile[ICON_COUNT][MAX_PATH];
    char texName[ICON_COUNT][64];
};

static Config  g_cfg;
static HMODULE g_hSelf = NULL;
static char    g_dir[MAX_PATH];
static char    g_iniPath[MAX_PATH];
static char    g_logPath[MAX_PATH];
static DWORD   g_t0 = 0;

static void Log(const char* fmt, ...)
{
    if (!g_cfg.log || !g_logPath[0])
        return;
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    _vsnprintf(buf, sizeof(buf) - 1, fmt, ap);
    va_end(ap);
    buf[sizeof(buf) - 1] = 0;
    FILE* f = fopen(g_logPath, "a");
    if (f)
    {
        DWORD t = GetTickCount() - g_t0;
        fprintf(f, "[+%lu.%03lus] %s\n", (unsigned long)(t / 1000), (unsigned long)(t % 1000), buf);
        fclose(f);
    }
}

static int ReadInt(const char* section, const char* key, int def)
{
    char buf[64];
    GetPrivateProfileStringA(section, key, "", buf, sizeof(buf), g_iniPath);
    char* c = strstr(buf, " ;");
    if (c) *c = 0;
    if (!buf[0]) return def;
    return (int)strtol(buf, NULL, 0);
}

static void ReadStr(const char* section, const char* key, const char* def, char* out, int size)
{
    GetPrivateProfileStringA(section, key, def, out, size, g_iniPath);
    char* c = strstr(out, " ;");
    if (c) *c = 0;
    int n = (int)strlen(out);
    while (n > 0 && (out[n - 1] == ' ' || out[n - 1] == '\t')) out[--n] = 0;
}

static void BuildPaths()
{
    char path[MAX_PATH] = { 0 };
    GetModuleFileNameA(g_hSelf, path, MAX_PATH);
    char* dot = strrchr(path, '.');
    if (!dot) dot = path + strlen(path);
    *dot = 0;
    strcpy(g_iniPath, path); strcat(g_iniPath, ".ini");
    // o log vai para a pasta %TEMP% (a pasta do jogo pode nao permitir gravar)
    char tmp[MAX_PATH] = { 0 };
    DWORD n = GetTempPathA(MAX_PATH, tmp);
    if (n > 0 && n < MAX_PATH - 40)
    {
        strcpy(g_logPath, tmp);
        strcat(g_logPath, "GTASASideMissionIcons.log");
    }
    else
    {
        strcpy(g_logPath, path); strcat(g_logPath, ".log");
    }

    strcpy(g_dir, path);
    char* slash = strrchr(g_dir, '\\');
    if (slash) slash[1] = 0; else g_dir[0] = 0;
}

// Texto da legenda (8 bits): ASCII, byte ANSI direto (ex.: A6 = broken bar), UTF-8 de 2 bytes (convertido para 1 byte,
// ex.: U+00A6) ou escape \\xHH.
static void DecodeLegendText(const char* src, char* out, int maxChars)
{
    int n = 0;
    const unsigned char* p = (const unsigned char*)src;
    while (*p && n < maxChars - 1)
    {
        unsigned c = *p;
        if (c == '\\' && (p[1] == 'x' || p[1] == 'X') && isxdigit(p[2]) && isxdigit(p[3]))
        {
            char h[3] = { (char)p[2], (char)p[3], 0 };
            out[n++] = (char)strtoul(h, NULL, 16);
            p += 4;
        }
        else if ((c & 0xE0) == 0xC0 && (p[1] & 0xC0) == 0x80)
        {
            unsigned cp = ((c & 0x1F) << 6) | (p[1] & 0x3F);
            out[n++] = (char)(cp < 0x100 ? cp : '?');
            p += 2;
        }
        else if ((c & 0xF0) == 0xE0 && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80)
        {
            out[n++] = '?';
            p += 3;
        }
        else
        {
            out[n++] = (char)c;
            p++;
        }
    }
    out[n] = 0;
}

static void LoadConfig()
{
    g_cfg.enabled            = ReadInt("Settings", "Enabled", 1);
    g_cfg.hideOnMission      = ReadInt("Settings", "HideDuringMission", 1);
    g_cfg.edgeMode           = ReadInt("Settings", "EdgeMode", 0);
    if (g_cfg.edgeMode < 0 || g_cfg.edgeMode > 1) g_cfg.edgeMode = 0;
    g_cfg.ignoreRequirements = ReadInt("Settings", "IgnoreRequirements", 0);
    g_cfg.hideCompleted      = ReadInt("Settings", "HideCompleted", 1);
    g_cfg.legend             = ReadInt("Legend", "Enabled", 1);
    {
        static const char* kLegKey[ICON_COUNT] = { "ChallengesName", "AssetsName", "BeatTheClockName" };
        static const char* kLegDef[ICON_COUNT] = { "Challenges", "Assets", "Beat the Clock" };
        for (int k = 0; k < ICON_COUNT; k++)
        {
            char tmp[96];
            ReadStr("Legend", kLegKey[k], kLegDef[k], tmp, sizeof(tmp));
            if (!tmp[0]) strcpy(tmp, kLegDef[k]);
            DecodeLegendText(tmp, g_cfg.legendName[k], 48);
        }
    }
    g_cfg.chiliadStartHour   = ReadInt("Chiliad", "StartHour", 7);
    g_cfg.chiliadEndHour     = ReadInt("Chiliad", "EndHour", 18);
    g_cfg.log                = ReadInt("Log", "Log", 1);
    static const char* kFileKey[ICON_COUNT] = { "StopwatchFile", "CashFile", "SwimFile" };
    static const char* kNameKey[ICON_COUNT] = { "StopwatchName", "CashName", "SwimName" };
    static const char* kFileDef[ICON_COUNT] = { "radar_stopwatch.txd", "radar_cash.txd", "radar_swim.txd" };
    static const char* kNameDef[ICON_COUNT] = { "radar_stopwatch", "radar_cash", "radar_swim" };
    for (int k = 0; k < ICON_COUNT; k++)
    {
        ReadStr("Texture", kFileKey[k], kFileDef[k], g_cfg.txdFile[k], sizeof(g_cfg.txdFile[k]));
        ReadStr("Texture", kNameKey[k], kNameDef[k], g_cfg.texName[k], sizeof(g_cfg.texName[k]));
        if (!g_cfg.txdFile[k][0]) strcpy(g_cfg.txdFile[k], kFileDef[k]);
        if (!g_cfg.texName[k][0]) strcpy(g_cfg.texName[k], kNameDef[k]);
    }
    for (int i = 0; i < PLACE_COUNT; i++)
    {
        char key[64];
        sprintf(key, "Show_%s", g_places[i].key);
        g_places[i].enabled = ReadInt("Missions", key, 1) != 0;
    }
}

// ---------------------------------------------------------------- tipos / estado
typedef void  (__cdecl* DrawBlips_t)(void);
typedef void* (__cdecl* RwStreamOpen_t)(int type, int access, const void* data);
typedef int   (__cdecl* RwStreamClose_t)(void* stream, void* data);
typedef void* (__cdecl* RwStreamFindChunk_t)(void* stream, unsigned type, unsigned* len, unsigned* ver);
typedef void* (__cdecl* TxdStreamRead_t)(void* stream);
typedef void* (__cdecl* TxdFindTexture_t)(void* dict, const char* name);

static void*       g_tex[ICON_COUNT]   = { NULL, NULL, NULL };   // RwTexture*
static bool        g_texOk[ICON_COUNT] = { false, false, false };
static int         g_texState = 0;               // 0 = nao tentou carregar, 1 = tentou (veja g_texOk)
static bool        g_dead = false;
static bool        g_loggedFirst = false;
static int         g_visLogged[PLACE_COUNT];

static bool SafeRead32(DWORD addr, DWORD* out)
{
    __try { *out = *(volatile DWORD*)addr; return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

static bool LoadTexture(int icon)
{
    const char* txdFile = g_cfg.txdFile[icon];
    const char* texName = g_cfg.texName[icon];
    char path[MAX_PATH];
    if (strchr(txdFile, ':') || txdFile[0] == '\\' || txdFile[0] == '/')
        strcpy(path, txdFile);
    else
    {
        strcpy(path, g_dir);
        strcat(path, txdFile);
    }

    DWORD attr = GetFileAttributesA(path);
    if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY))
    {
        Log("ERRO: arquivo de textura nao encontrado: %s", path);
        return false;
    }

    void* stream = ((RwStreamOpen_t)ADDR_RWSTREAMOPEN)(2 /*rwSTREAMFILENAME*/, 1 /*rwSTREAMREAD*/, path);
    if (!stream)
    {
        Log("ERRO: RwStreamOpen falhou para %s", path);
        return false;
    }

    void* dict = NULL;
    if (((RwStreamFindChunk_t)ADDR_RWFINDCHUNK)(stream, 0x16 /*rwID_TEXDICTIONARY*/, NULL, NULL))
        dict = ((TxdStreamRead_t)ADDR_TXD_STREAMREAD)(stream);
    ((RwStreamClose_t)ADDR_RWSTREAMCLOSE)(stream, NULL);

    if (!dict)
    {
        Log("ERRO: %s nao e um TXD valido (precisa ser D3D9, plataforma 9).", path);
        return false;
    }

    g_tex[icon] = ((TxdFindTexture_t)ADDR_TXD_FINDTEX)(dict, texName);
    if (!g_tex[icon])
    {
        Log("ERRO: a textura \"%s\" nao existe em %s", texName, path);
        return false;
    }
    Log("textura \"%s\" carregada de %s", texName, path);
    return true;
}

// ---------------------------------------------------------------- regras
static int ReadVar(DWORD var)
{
    DWORD v = 0;
    if (!SafeRead32(ADDR_SCRIPTSPACE + var, &v))
        return 0;
    return (int)v;
}

// ---- Beat the Clock: o jogo so guarda "completou alguma vez" ($7224). Para saber se os DOIS cursos foram completados,
// o mod detecta o fim com sucesso (a thread de missao "TRIA" ativa e o dinheiro sobe 10000 x curso, premio do script)
// e grava o curso completado nos bits 1 e 2 de $7224 (variavel global, entra no savegame). O script do jogo so
// compara essa variavel com 0, entao os bits extras nao atrapalham. So gravamos depois que o proprio script marcou 1.
static int  g_lastMoney = 0;
static bool g_moneyInit = false;
static DWORD g_triaPending = 0;     // bits (1 = LS, 2 = LV) detectados e ainda nao gravados

static bool TriaThreadActive()
{
    BYTE* sc = (BYTE*)*(volatile DWORD*)ADDR_ACTIVE_SCRIPTS;
    for (int guard = 0; sc && guard < 256; guard++)
    {
        if (memcmp(sc + 8, "TRIA\0\0\0\0", 8) == 0)
            return true;
        sc = (BYTE*)*(volatile DWORD*)sc;
    }
    return false;
}

static void UpdateTriathlon()
{
    int money = *(volatile int*)ADDR_PLAYER_MONEY;
    int delta = g_moneyInit ? money - g_lastMoney : 0;
    g_lastMoney = money;
    g_moneyInit = true;

    if (delta > 0 && TriaThreadActive())
    {
        int course = ReadVar(VAR_TRIA_COURSE);
        if ((course == 1 || course == 2) && delta == 10000 * course)
        {
            g_triaPending |= (DWORD)course;
            Log("Beat the Clock: curso %d completado (premio de %d detectado).", course, delta);
        }
    }
    if (g_triaPending)
    {
        DWORD cur = (DWORD)ReadVar(DONE_TRIATHLON);
        if (cur != 0)                                   // o script ja marcou a 1a vez
        {
            DWORD nv = cur | (g_triaPending << 1);
            if (nv != cur)
            {
                *(volatile DWORD*)(ADDR_SCRIPTSPACE + DONE_TRIATHLON) = nv;
                Log("Beat the Clock: cursos completados gravados ($%u = 0x%X).", (unsigned)DONE_TRIATHLON, (unsigned)nv);
            }
            g_triaPending = 0;
        }
    }
}

static bool PlaceVisible(const Place& pl)
{
    if (!pl.enabled)
        return false;
    if (g_cfg.hideCompleted)
    {
        DWORD dv = (DWORD)ReadVar(pl.doneVar);
        if (pl.doneMask ? ((dv & pl.doneMask) == pl.doneMask) : (dv != 0))
            return false;
    }
    if (g_cfg.ignoreRequirements)
        return true;
    if (ReadVar(pl.gateVar) < pl.gateMin)
        return false;
    if (pl.rule == RULE_CHILIAD_HOURS)
    {
        int h = *(volatile BYTE*)ADDR_CLOCK_HOURS;
        return h >= g_cfg.chiliadStartHour && h < g_cfg.chiliadEndHour;
    }
    if (pl.rule == RULE_WEEKEND)
    {
        int d = *(volatile BYTE*)ADDR_CLOCK_DAY;       // 1 = domingo ... 7 = sabado
        return d == 1 || d == 7;
    }
    return true;
}

// ---------------------------------------------------------------- injecao de blips temporarios
// ids de sprite cuja classe (tabela 0x583BE4) desenha na 3a passada = por cima dos outros icones do radar
static const int kTopIds[] = { 62, 61, 60, 59, 58, 47, 46, 44, 43, 42, 40, 38, 37, 34, 28, 26, 25, 24, 23, 21, 18, 16, 15, 13, 12, 8 };
static const int kTopIdCount = (int)(sizeof(kTopIds) / sizeof(kTopIds[0]));

static int  g_pinId[ICON_COUNT]       = { 0, 0, 0 };          // id de sprite fixo de cada icone (estavel, para a legenda)
static bool g_mapIcon[ICON_COUNT]     = { false, false, false }; // icone desenhado no ultimo DrawBlips do mapa

struct Injected { BYTE* entry; BYTE saved[BLIP_SIZE]; };
static Injected g_inj[BLIP_COUNT];
static int      g_injCount = 0;
struct SavedTex { int id; DWORD value; };
static SavedTex g_savedTex[ICON_COUNT];
static int      g_savedTexCount = 0;

static void InjectBlips()
{
    g_injCount = 0;
    g_savedTexCount = 0;
    if (g_texState == 0)
    {
        g_texState = 1;
        for (int k = 0; k < ICON_COUNT; k++)
            g_texOk[k] = LoadTexture(k);
    }
    if (!g_texOk[0] && !g_texOk[1] && !g_texOk[2])
        return;
    if (g_cfg.hideOnMission && ReadVar(VAR_ONMISSION) != 0)
        return;                                        // o script so inicia essas atividades fora de missao

    bool mapMode = *(volatile BYTE*)ADDR_MAPFLAG != 0;
    if (mapMode)
        for (int k = 0; k < ICON_COUNT; k++) g_mapIcon[k] = false;

    struct Want { float x, y; int icon; } want[16];
    int nw = 0;
    for (int i = 0; i < PLACE_COUNT && nw < 16; i++)
    {
        bool vis = g_texOk[g_places[i].icon] && PlaceVisible(g_places[i]);
        if ((int)vis != g_visLogged[i])
        {
            g_visLogged[i] = (int)vis;
            Log("%s: %s", g_places[i].name, vis ? "visivel" : "oculto");
        }
        if (!vis) continue;
        want[nw].x = g_places[i].x; want[nw].y = g_places[i].y; want[nw].icon = g_places[i].icon; nw++;
    }
    if (nw == 0)
        return;

    if (!g_loggedFirst)
    {
        g_loggedFirst = true;
        Log("primeiro desenho com icones (%d).", nw);
    }

    // um id de sprite livre por tipo de icone (nenhum blip do jogo em uso o tem neste quadro)
    int iconId[ICON_COUNT] = { 0, 0, 0 };
    {
        bool taken[64];
        memset(taken, 0, sizeof(taken));
        for (int b = 0; b < BLIP_COUNT; b++)
        {
            BYTE* e = (BYTE*)(ADDR_BLIPS + b * BLIP_SIZE);
            if (e[0x25] & 0x02)
            {
                int sp = (signed char)e[0x24];
                if (sp >= 0 && sp < 64) taken[sp] = true;
            }
        }
        for (int k = 0; k < nw; k++)
        {
            int ic = want[k].icon;
            if (iconId[ic]) continue;
            int id = g_pinId[ic];
            if (id == 0 || taken[id])
            {
                id = 0;
                for (int n = 0; n < kTopIdCount; n++)
                {
                    int c = kTopIds[n];
                    bool used = taken[c];
                    for (int o = 0; o < ICON_COUNT; o++) if (o != ic && g_pinId[o] == c) used = true;
                    if (!used) { id = c; break; }
                }
                if (!id) break;
                g_pinId[ic] = id;
            }
            taken[id] = true;
            iconId[ic] = id;
            if (mapMode) g_mapIcon[ic] = true;
            DWORD* slot = (DWORD*)(ADDR_SPRITE_TABLE + id * 4);
            g_savedTex[g_savedTexCount].id = id;
            g_savedTex[g_savedTexCount].value = *slot;
            g_savedTexCount++;
            *slot = (DWORD)g_tex[ic];
        }
    }

    int slot = BLIP_COUNT - 1;                          // vagas do FIM: desenhadas por ultimo dentro da passada
    for (int k = 0; k < nw; k++)
    {
        if (!iconId[want[k].icon])
            continue;
        while (slot >= 0 && (*(BYTE*)(ADDR_BLIPS + slot * BLIP_SIZE + 0x25) & 0x02))
            slot--;
        if (slot < 0)
            break;
        BYTE* e = (BYTE*)(ADDR_BLIPS + slot * BLIP_SIZE);
        Injected& in = g_inj[g_injCount++];
        in.entry = e;
        memcpy(in.saved, e, BLIP_SIZE);

        memset(e, 0, BLIP_SIZE);
        *(float*)(e + 0x08) = want[k].x;
        *(float*)(e + 0x0C) = want[k].y;
        *(float*)(e + 0x10) = 0.0f;
        *(BYTE*)(e + 0x24) = (BYTE)iconId[want[k].icon];     // sprite
        // +0x25: bit1 = em uso; bit2 = curto alcance (some do radar quando longe). No mapa nao ha borda.
        *(BYTE*)(e + 0x25) = (BYTE)(0x02 | ((g_cfg.edgeMode == 1 || mapMode) ? 0x00 : 0x04));
        *(BYTE*)(e + 0x26) = (BYTE)((4 << 2) | 2);           // tipo 4 (coordenada), exibicao 2 (so blip)
        slot--;
    }
}

static void RestoreBlips()
{
    for (int k = 0; k < g_injCount; k++)
        memcpy(g_inj[k].entry, g_inj[k].saved, BLIP_SIZE);
    for (int k = 0; k < g_savedTexCount; k++)
        *(DWORD*)(ADDR_SPRITE_TABLE + g_savedTex[k].id * 4) = g_savedTex[k].value;
    g_injCount = 0;
    g_savedTexCount = 0;
}

// ---------------------------------------------------------------- legenda do mapa
// O jogo adiciona a legenda do mapa (lista de ids de sprite) quando desenha cada blip. Como nossos blips usam ids
// de sprite "emprestados", a legenda mostraria o icone e o nome originais desses ids. Por isso a linha da legenda
// e desenhada por este gancho com a nossa textura e o nome do .ini (uma linha por categoria).
static int LegendIconForId(int id)
{
    for (int k = 0; k < ICON_COUNT; k++)
        if (g_pinId[k] == id && g_mapIcon[k] && g_texOk[k])
            return k;
    return -1;
}

static void PurgeLegend()
{
    short* list = (short*)ADDR_LEGEND_LIST;
    short* cnt  = (short*)ADDR_LEGEND_COUNT;
    int n = *cnt, w = 0;
    if (n < 0 || n > BLIP_COUNT) return;
    for (int r = 0; r < n; r++)
    {
        bool ours = false;
        for (int k = 0; k < ICON_COUNT; k++)
            if (g_mapIcon[k] && g_pinId[k] == list[r]) ours = true;
        if (!ours) list[w++] = list[r];
    }
    *cnt = (short)w;
}

typedef void (__cdecl* DrawLegend_t)(int a, int b, int id);
typedef char* (__fastcall* TextGet_t)(void* self, void* edx, const char* key);
static DrawLegend_t g_origLegend  = NULL;
static TextGet_t    g_origTextGet = NULL;
static const char* g_overrideText = NULL;
static bool g_textHooked = false;

static char* __fastcall hkTextGet(void* self, void* edx, const char* key)
{
    if (g_overrideText)
        return (char*)g_overrideText;
    return g_origTextGet(self, edx, key);
}

static void __cdecl hkLegend(int a, int b, int id)
{
    int k = (g_cfg.legend && g_textHooked && !g_dead && id >= 0 && id < 64) ? LegendIconForId(id) : -1;
    DWORD* slot = NULL;
    DWORD saved = 0;
    if (k >= 0)
    {
        slot = (DWORD*)(ADDR_SPRITE_TABLE + id * 4);
        saved = *slot;
        *slot = (DWORD)g_tex[k];
        g_overrideText = g_cfg.legendName[k];
    }
    g_origLegend(a, b, id);
    if (slot)
    {
        *slot = saved;
        g_overrideText = NULL;
    }
}

// ---------------------------------------------------------------- ganchos
static DrawBlips_t g_origMap   = NULL;
static DrawBlips_t g_origRadar = NULL;

static void RunHooked(DrawBlips_t orig)
{
    if (!g_dead)
    {
        __try { UpdateTriathlon(); InjectBlips(); }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            g_dead = true;
            Log("ERRO: excecao ao preparar os icones; o mod foi desativado nesta sessao.");
        }
    }

    orig();

    if (!g_cfg.legend || !g_textHooked)
    {
        __try { if (*(volatile BYTE*)ADDR_MAPFLAG != 0) PurgeLegend(); }   // sem nome certo: nao deixa linha errada na legenda
        __except (EXCEPTION_EXECUTE_HANDLER) { }
    }

    if (g_injCount > 0 || g_savedTexCount > 0)
    {
        __try { RestoreBlips(); }
        __except (EXCEPTION_EXECUTE_HANDLER) { g_dead = true; Log("ERRO: excecao ao restaurar os blips."); }
    }
}

static void __cdecl hkDrawBlipsMap(void)   { RunHooked(g_origMap); }
static void __cdecl hkDrawBlipsRadar(void) { RunHooked(g_origRadar); }

static bool PatchSite(DWORD site, BYTE opcode, void* hook, DrawBlips_t* origOut, const char* what)
{
    BYTE* p = (BYTE*)site;
    if (p[0] != opcode)
    {
        Log("ERRO: instrucao inesperada em 0x%08X (%s): %02X. Esse ponto NAO foi desviado.", (unsigned)site, what, p[0]);
        return false;
    }
    DWORD target = site + 5 + *(int*)(p + 1);
    *origOut = (DrawBlips_t)target;
    DWORD old = 0;
    if (!VirtualProtect(p + 1, 4, PAGE_EXECUTE_READWRITE, &old))
    {
        Log("ERRO: VirtualProtect falhou em 0x%08X (erro %lu)", (unsigned)site, (unsigned long)GetLastError());
        return false;
    }
    *(int*)(p + 1) = (int)((DWORD)hook - (site + 5));
    VirtualProtect(p + 1, 4, old, &old);
    FlushInstructionCache(GetCurrentProcess(), p, 5);
    Log("%s: 0x%08X desviado (destino original 0x%08X).", what, (unsigned)site, (unsigned)target);
    return true;
}

static void Init()
{
    g_t0 = GetTickCount();
    BuildPaths();
    LoadConfig();
    for (int i = 0; i < PLACE_COUNT; i++) g_visLogged[i] = -1;

    if (g_cfg.log)
    {
        FILE* f = fopen(g_logPath, "w");
        if (f) fclose(f);
        SYSTEMTIME st;
        GetLocalTime(&st);
        Log("=== GTASASideMissionIcons.asi iniciado em %04d-%02d-%02d %02d:%02d:%02d ===", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
        Log("ini: %s (%s)", g_iniPath, GetFileAttributesA(g_iniPath) == INVALID_FILE_ATTRIBUTES ? "NAO ENCONTRADO - usando valores padrao" : "ok");
        Log("[Settings] Enabled=%d HideDuringMission=%d EdgeMode=%d IgnoreRequirements=%d HideCompleted=%d", g_cfg.enabled, g_cfg.hideOnMission, g_cfg.edgeMode, g_cfg.ignoreRequirements, g_cfg.hideCompleted);
        Log("[Legend] Enabled=%d", g_cfg.legend);
        Log("[Chiliad] das %dh ate %dh", g_cfg.chiliadStartHour, g_cfg.chiliadEndHour);
        Log("texturas: Cronometro=%s/%s Dinheiro=%s/%s Nadador=%s/%s", g_cfg.txdFile[0], g_cfg.texName[0], g_cfg.txdFile[1], g_cfg.texName[1], g_cfg.txdFile[2], g_cfg.texName[2]);
    }

    DWORD ver = 0;
    if (!SafeRead32(VERSION_ADDR, &ver) || (ver & 0xFFFF) != VERSION_SA_1_0)
    {
        Log("Nao e o GTA San Andreas 1.0 US: o mod NAO foi ativado.");
        return;
    }
    if (!g_cfg.enabled)
    {
        Log("Enabled=0: mod desligado.");
        return;
    }
    bool a = PatchSite(ADDR_DRAWBLIPS_CALL_MAP, 0xE8, (void*)&hkDrawBlipsMap, &g_origMap, "mapa do menu");
    bool b = PatchSite(ADDR_DRAWBLIPS_JMP_RADAR, 0xE9, (void*)&hkDrawBlipsRadar, &g_origRadar, "radar");
    if (g_cfg.legend)
    {
        bool lg = PatchSite(ADDR_LEGEND_CALL, 0xE8, (void*)&hkLegend, (DrawBlips_t*)&g_origLegend, "legenda do mapa");
        bool tx = false;
        if (lg)
        {
            BYTE* f = (BYTE*)ADDR_TEXT_GET;
            static const BYTE sig[5] = { 0x83, 0xEC, 0x20, 0x56, 0x57 };
            if (f[0] == 0xE9)                       // ja desviado por outro mod: encadeia
            {
                DWORD target = ADDR_TEXT_GET + 5 + *(int*)(f + 1);
                g_origTextGet = (TextGet_t)target;
                DWORD old = 0;
                if (VirtualProtect(f + 1, 4, PAGE_EXECUTE_READWRITE, &old))
                {
                    *(int*)(f + 1) = (int)((DWORD)&hkTextGet - (ADDR_TEXT_GET + 5));
                    VirtualProtect(f + 1, 4, old, &old);
                    FlushInstructionCache(GetCurrentProcess(), f, 5);
                    tx = true;
                }
            }
            else if (memcmp(f, sig, 5) == 0)
            {
                BYTE* tr = (BYTE*)VirtualAlloc(NULL, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
                DWORD old = 0;
                if (tr && VirtualProtect(f, 5, PAGE_EXECUTE_READWRITE, &old))
                {
                    memcpy(tr, sig, 5);
                    tr[5] = 0xE9;
                    *(int*)(tr + 6) = (int)((ADDR_TEXT_GET + 5) - ((DWORD)tr + 10));
                    g_origTextGet = (TextGet_t)tr;
                    f[0] = 0xE9;
                    *(int*)(f + 1) = (int)((DWORD)&hkTextGet - (ADDR_TEXT_GET + 5));
                    VirtualProtect(f, 5, old, &old);
                    FlushInstructionCache(GetCurrentProcess(), f, 5);
                    tx = true;
                }
            }
            else
                Log("ERRO: inicio de CText::Get diferente do esperado (%02X %02X %02X %02X %02X).", f[0], f[1], f[2], f[3], f[4]);
        }
        g_textHooked = lg && tx;
        Log("legenda do mapa: %s", g_textHooked ? "ativa (nome e icone proprios)" : "NAO ativada (as linhas de legenda dos icones serao removidas)");
    }
    Log("inicializacao concluida (mapa=%d radar=%d).", (int)a, (int)b);
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        g_hSelf = hModule;
        DisableThreadLibraryCalls(hModule);
        Init();
    }
    return TRUE;
}
