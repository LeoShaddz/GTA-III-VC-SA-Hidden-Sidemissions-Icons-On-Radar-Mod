// GTA3SideMissionIcons.asi - GTA III 1.0 (PC)
//
// Mostra no radar um icone no local onde comecam as missoes secundarias (carro = Off-Road, controle = RC, "M" = Marty):
//
//   Off-Road:  Patriot Playground, Multistorey Mayhem, A Ride in the Park, Gripped!
//   Veiculos de controle remoto (RC): Diablo Destruction, Mafia Massacre, Casino Calamity, Rumpo Rampage
//   Marty Chonks: The Crook, The Thieves, The Wife, Her Lover
//
// As missoes do Marty tem regras proprias (iguais as do script do jogo): o icone so aparece das 9h as 19h do relogio
// do jogo, so depois de completar "Drive Misty For Me" (que libera o Marty), e mostra uma vez so ate o fim da
// quarta missao ("Her Lover"): as quatro comecam no mesmo lugar (o telefone publico em Trenton), e cada uma so
// libera a proxima depois de concluida; terminada a ultima, o icone some para sempre.
//
// Todos os icones aparecem no radar quando o local esta ao alcance. Com EdgeMode=2 (padrao), a PRIMEIRA
// missao ainda nao completada de cada categoria fica PRESA NA BORDA do radar quando esta longe; ao completar,
// a proxima nao completada da lista assume (missoes feitas fora de ordem sao puladas). Ordem:
//   Off-Road: Patriot Playground -> Multistorey Mayhem -> A Ride in the Park -> Gripped!
//   RC:       Diablo Destruction -> Mafia Massacre -> Casino Calamity -> Rumpo Rampage
// O icone do Marty (so o da missao atual, 9h-19h) tambem fica preso na borda.
// EdgeMode: 0 = nada preso na borda; 1 = nada preso, exceto o Marty; 2 = primeira de cada categoria + Marty;
//           3 = todos os icones presos na borda quando longe.
// HideCompleted: 0 = completadas continuam; 1 = completadas somem; 2 = completadas somem e, quando TODAS as missoes
//           da categoria (Off-Road ou RC) estao completas, os icones dela voltam (sem ficar presos na borda).
//           Nenhum dos dois altera as regras proprias do Marty (some de vez apos "Her Lover").
// Condicoes: A Ride in the Park e Casino Calamity so aparecem depois de "Last Requests"; Gripped! e Rumpo Rampage
// so depois de "A Drop in the Ocean". 
// IgnoreRequirements=1: ignora Last Requests, A Drop in the Ocean, The Exchange e Drive Misty For Me (icones desde o
// inicio do jogo, mas nunca durante missoes). Multistorey Mayhem tambem so aparece depois de Last Requests.
// RequireExchange=1: nenhum icone do mod aparece antes de completar "The Exchange".
// Variaveis de "missao completada" (ScriptSpace + offset): Patriot 0x5E8, Ride 0x5EC, Gripped 0x5F0, Mayhem 0x5F4,
//   Diablo 0x664, Mafia 0x668, Casino 0x66C, Rumpo 0x670, Last Requests 0x43C, A Drop in the Ocean 0x544,
//   The Exchange 0x5C0 (g1472, script CAT2).
//
// Mapa do menu de pausa (mod Interactive Menu Map / MenuMapIII.asi): os icones tambem aparecem la, sem legenda
// (secao [MenuMap] do .ini). Veja o bloco "mapa do menu" mais abaixo para o funcionamento.
//
// Os icones vem de arquivos .txd ao lado do .asi: radar_offroad.txd (Off-Road), radar_rc.txd (RC) e radar_m.txd (Marty),
// cada um com uma textura de mesmo nome (veja [Texture] no .ini).
// O mod nao cria blips: ele desenha o sprite por conta propria, entao nao ocupa nenhuma das 32 vagas do radar.
//
// Onde fica cada icone (tirado do main.scm do GTA III 1.0; sao os locais que o proprio script testa para
// iniciar a missao):
//   RC (o script testa o jogador parado na posicao x, y, z com raio 5):
//     Diablo Destruction  ( 1014.0,  -120.0)
//     Mafia Massacre      ( 1158.0,  -309.0)
//     Casino Calamity     ( -636.0,    65.0)
//     Rumpo Rampage       (  366.0, -1312.0)
//   Off-Road (o script testa o jogador dentro do veiculo e dentro de uma area; o icone fica no centro dela):
//     Patriot Playground  area (1294,-656)-(1316,-638)  -> ( 1305.0,  -647.0)   [Patriot]
//     A Ride in the Park  area (  58,-595)-(  68,-585)  -> (   63.0,  -590.0)   [Landstalker]
//     Gripped!            area (-230, 255)-(-210, 275)  -> ( -220.0,   265.0)   [Patriot]
//     Multistorey Mayhem  area ( 238,-612)-( 267,-469)  -> (  252.5,  -540.5)   [Stallion]
//   Marty Chonks (script MEAT1..MEAT4): o jogador parado a pe em (1224.56, -840.25, z 15) raio 1x1x2, das 9h as 19h
//     (hora >= 9 e hora < 19), fora de missao. Variaveis globais do script (ScriptSpace + offset):
//       +0x3E8 (g1000) = 1 quando "Drive Misty For Me" foi completada (o script inicia a conversa do Marty)
//       +0x484 (g1156) = 1 quando The Crook foi completada      +0x488 (g1160) = 1 quando The Thieves foi completada
//       +0x48C (g1164) = 1 quando The Wife foi completada       +0x490 (g1168) = 1 quando Her Lover foi completada
//
// Como funciona:
//   - Prioridade: o mod desvia o call de TransformRadarPointToScreenSpace que o proprio CRadar::DrawBlips faz logo no
//     inicio (0x004A436D), antes do laco dos blips. Como isso ocorre DENTRO do DrawBlips, os icones deste mod sao
//     desenhados depois de qualquer icone que outro mod (GTA3RadarIcons: Pay'n'Spray, bombas, Ammu-Nation) desenhe
//     antes de chamar o DrawBlips, e antes dos blips do jogo. Resultado: ficam POR CIMA dos icones de loja, no mesmo
//     nivel dos icones das missoes principais, e objetivos de missao e o marcador do jogador continuam por cima.
//     Nao depende da ordem de carregamento dos .asi. (Plano B, se esse call nao puder ser desviado: o mod desvia a
//     chamada de CRadar::DrawBlips em 0x00508499 e desenha antes dela, como nas versoes anteriores.)
//   - O desenho usa a propria CRadar::DrawRadarSprite do jogo (mesmo tamanho dos outros icones do radar).
//     Como ela le o sprite numa tabela (CRadar::RadarSprites, 0x005F6CA4) e a posicao 0 ("sem sprite") nao
//     e usada, o mod coloca seu CSprite2d nessa posicao so durante a chamada e depois restaura.
//   - O .txd e lido na primeira vez que o radar e desenhado (o RenderWare ja esta pronto), com as funcoes do
//     proprio jogo: RwStreamOpen / RwStreamFindChunk / RwTexDictionaryGtaStreamRead, e CSprite2d::SetTexture.
//
// Enderecos (gta3.exe 1.0, verificados no executavel):
//   0x00508499  unico call para CRadar::DrawBlips (0x004A42F0, void cdecl)
//   0x004A50D0  CRadar::TransformRealWorldPointToRadarSpace(float out[2], const float in[2])  (cdecl)
//   0x004A5040  CRadar::TransformRadarPointToScreenSpace(float out[2], const float in[2])     (cdecl)
//   0x004A5EF0  CRadar::DrawRadarSprite(int sprite, float x, float y, int alpha)              (cdecl)
//   0x005F6CA4  CRadar::RadarSprites[21] (ponteiros para CSprite2d; [0] = NULL)
//   0x005A43C0  RwRenderStateSet(int state, int value)                                         (cdecl)
//   0x005A3FE0  RwStreamOpen(type, access, data)      0x005AA540  RwStreamFindChunk(stream, type, len, ver)
//   0x005A3F10  RwStreamClose(stream, data)           0x005924A0  RwTexDictionaryGtaStreamRead(stream)
//   0x005A7570  RwTexDictionaryGetCurrent()           0x005A7550  RwTexDictionarySetCurrent(dict)
//   0x0051EA40  CSprite2d::SetTexture(char* name)  (thiscall, usa o dicionario atual)
//   0x006FAD68 / 0x0095CD89  flags que o proprio DrawBlips confere antes de desenhar
//   0x0095CDA6  CClock::ms_nGameClockHours (BYTE, 0-23)
//   0x0074B248  CTheScripts::ScriptSpace; 0x008F1B64 = offset da variavel global "jogador em missao"
//
// Compilar (x86, MSVC):  cl /nologo /O2 /MD /LD /W3 GTA3SideMissionIcons.cpp /Fe:GTA3SideMissionIcons.asi /link /DLL

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

static const DWORD EXE_ENTRY_RVA = 0x1C1E70;

static const DWORD ADDR_DRAWBLIPS_CALL = 0x00508499;
static const DWORD ADDR_XFORM_WORLD    = 0x004A50D0;
static const DWORD ADDR_XFORM_SCREEN   = 0x004A5040;
static const DWORD ADDR_DRAWSPRITE     = 0x004A5EF0;
static const DWORD ADDR_SPRITE_TABLE   = 0x005F6CA4;
static const DWORD ADDR_RENDERSTATESET = 0x005A43C0;
static const DWORD ADDR_RWSTREAMOPEN   = 0x005A3FE0;
static const DWORD ADDR_RWSTREAMCLOSE  = 0x005A3F10;
static const DWORD ADDR_RWFINDCHUNK    = 0x005AA540;
static const DWORD ADDR_TXD_STREAMREAD = 0x005924A0;
static const DWORD ADDR_TXD_GETCUR     = 0x005A7570;
static const DWORD ADDR_TXD_SETCUR     = 0x005A7550;
static const DWORD ADDR_SPRITE_SETTEX  = 0x0051EA40;
static const DWORD ADDR_RADAR_FLAG_A   = 0x006FAD68;   // 1 = DrawBlips nao desenha
static const DWORD ADDR_RADAR_FLAG_B   = 0x0095CD89;   // 0 = DrawBlips nao desenha
static const DWORD ADDR_CLOCK_HOURS    = 0x0095CDA6;   // hora do jogo (0-23)
static const DWORD ADDR_SCRIPTSPACE    = 0x0074B248;
static const DWORD ADDR_ONMISSION_OFF  = 0x008F1B64;   // offset da variavel "em missao" no ScriptSpace

// variaveis globais do script (offset dentro do ScriptSpace)
static const DWORD VAR_MISTY_DONE  = 0x3E8;   // "Drive Misty For Me" completada (libera o Marty)
static const DWORD VAR_MEAT1_DONE  = 0x484;   // The Crook
static const DWORD VAR_MEAT2_DONE  = 0x488;   // The Thieves
static const DWORD VAR_MEAT3_DONE  = 0x48C;   // The Wife
static const DWORD VAR_MEAT4_DONE  = 0x490;   // Her Lover

// "Last Requests" e "A Drop in the Ocean" (missoes da historia que liberam parte das secundarias)
static const DWORD VAR_LASTREQ_DONE  = 0x43C;   // Last Requests (g1084)
static const DWORD VAR_DROPOCEAN_DONE = 0x544;  // A Drop in the Ocean (g1348)

static const DWORD VAR_EXCHANGE_DONE = 0x5C0;  // The Exchange (g1472, script CAT2)

enum PlaceKind { KIND_ALWAYS = 0, KIND_MARTY = 1 };
enum Category  { CAT_NONE = 0, CAT_OFFROAD = 1, CAT_RC = 2 };
enum IconId    { ICON_OFFROAD = 0, ICON_RC = 1, ICON_MARTY = 2, ICON_COUNT = 3 };   // um icone (textura) por tipo

struct Place
{
    const char* name;
    const char* key;      // chave no .ini: Show_<key>
    float x, y;
    int   enabled;
    int   kind;
    int   category;       // CAT_*: a ordem da tabela dentro da categoria e a ordem em que as missoes aparecem
    DWORD doneVar;        // offset da variavel "missao completada" (0 = nao se aplica)
    DWORD gateVar;        // offset de uma variavel que precisa ser 1 para esta missao poder ser a atual (0 = nenhuma)
};

static Place g_places[] =
{
    // Off-Road, na ordem: Patriot Playground -> Multistorey Mayhem -> A Ride in the Park -> Gripped!
    { "Patriot Playground",   "PatriotPlayground",  1305.0f,  -647.0f, 1, KIND_ALWAYS, CAT_OFFROAD, 0x5E8, 0 },
    { "Multistorey Mayhem",   "MultistoreyMayhem",   252.5f,  -540.5f, 1, KIND_ALWAYS, CAT_OFFROAD, 0x5F4, VAR_LASTREQ_DONE },
    { "A Ride in the Park",   "RideInThePark",        63.0f,  -590.0f, 1, KIND_ALWAYS, CAT_OFFROAD, 0x5EC, VAR_LASTREQ_DONE },
    { "Gripped!",             "Gripped",            -220.0f,   265.0f, 1, KIND_ALWAYS, CAT_OFFROAD, 0x5F0, VAR_DROPOCEAN_DONE },
    // RC, na ordem: Diablo Destruction -> Mafia Massacre -> Casino Calamity -> Rumpo Rampage
    { "Diablo Destruction",   "DiabloDestruction",  1014.0f,  -120.0f, 1, KIND_ALWAYS, CAT_RC, 0x664, 0 },
    { "Mafia Massacre",       "MafiaMassacre",      1158.0f,  -309.0f, 1, KIND_ALWAYS, CAT_RC, 0x668, 0 },
    { "Casino Calamity",      "CasinoCalamity",     -636.0f,    65.0f, 1, KIND_ALWAYS, CAT_RC, 0x66C, VAR_LASTREQ_DONE },
    { "Rumpo Rampage",        "RumpoRampage",        366.0f, -1312.0f, 1, KIND_ALWAYS, CAT_RC, 0x670, VAR_DROPOCEAN_DONE },
    // Marty Chonks: The Crook / The Thieves / The Wife / Her Lover (todas comecam no telefone publico de Trenton)
    { "Marty Chonks",         "MartyChonks",        1224.5625f, -840.25f, 1, KIND_MARTY, CAT_NONE, 0, 0 },
};
static const int PLACE_COUNT = (int)(sizeof(g_places) / sizeof(g_places[0]));

// ---------------------------------------------------------------- config / log
struct Config
{
    int  enabled;
    int  hideOnMission;
    int  edgeMode;           // 0 = nada preso na borda; 1 = so o Marty; 2 = primeira de cada categoria + Marty; 3 = todos
    int  hideCompleted;      // 0 = completadas continuam; 1 = completadas somem; 2 = somem e, ao completar todas, todas voltam
    int  mapIcons;           // 1 = tambem desenha os icones no mapa do menu de pausa (Interactive Menu Map)
    char mapModule[64];      // nome do .asi do Interactive Menu Map
    int  ignoreRequirements; // 1 = nenhum requisito de missao completada para os icones aparecerem
    int  requireExchange;    // 1 = nenhum icone do mod aparece antes de completar "The Exchange"
    int  martyStartHour;     // o Marty so atende a partir desta hora (inclusive)
    int  martyEndHour;       // ... ate esta hora (exclusive)
    int  log;
    int  legend;             // 1 = adiciona as categorias na legenda do Interactive Menu Map
    char legendName[3][16];  // nomes na legenda: [0] Off-road, [1] RC, [2] Marty (maximo 15 caracteres)
    char txdFile[3][MAX_PATH];   // [ICON_OFFROAD], [ICON_RC], [ICON_MARTY]
    char texName[3][64];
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
    char* c = strstr(buf, " ;");          // comentario no fim da linha
    if (c) *c = 0;
    if (!buf[0]) return def;
    return (int)strtol(buf, NULL, 0);
}

static void ReadStr(const char* section, const char* key, const char* def, char* out, int size)
{
    GetPrivateProfileStringA(section, key, def, out, size, g_iniPath);
    char* c = strstr(out, " ;");
    if (c) *c = 0;
    // tira espacos do fim
    int n = (int)strlen(out);
    while (n > 0 && (out[n - 1] == ' ' || out[n - 1] == '\t')) out[--n] = 0;
}

// Texto da legenda: ASCII, ou o byte ANSI (ex.: A2 = cent), ou UTF-8 de 2 bytes (convertido para 1 byte), ou \xHH.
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

static void BuildPaths()
{
    char path[MAX_PATH] = { 0 };
    GetModuleFileNameA(g_hSelf, path, MAX_PATH);
    char* dot = strrchr(path, '.');
    if (!dot) dot = path + strlen(path);
    *dot = 0;
    strcpy(g_iniPath, path); strcat(g_iniPath, ".ini");
    strcpy(g_logPath, path); strcat(g_logPath, ".log");

    strcpy(g_dir, path);
    char* slash = strrchr(g_dir, '\\');
    if (slash) slash[1] = 0; else g_dir[0] = 0;
}

static void LoadConfig()
{
    g_cfg.enabled       = ReadInt("Settings", "Enabled", 1);
    g_cfg.hideOnMission = ReadInt("Settings", "HideDuringMission", 1);
    g_cfg.edgeMode      = ReadInt("Settings", "EdgeMode", 2);
    if (g_cfg.edgeMode < 0 || g_cfg.edgeMode > 3) g_cfg.edgeMode = 2;
    g_cfg.hideCompleted = ReadInt("Settings", "HideCompleted", 1);
    g_cfg.requireExchange = ReadInt("Settings", "RequireExchange", 0);
    g_cfg.ignoreRequirements = ReadInt("Settings", "IgnoreRequirements", 0);
    g_cfg.mapIcons      = ReadInt("MenuMap", "Enabled", 1);
    ReadStr("MenuMap", "Module", "MenuMapIII.asi", g_cfg.mapModule, sizeof(g_cfg.mapModule));
    if (!g_cfg.mapModule[0]) strcpy(g_cfg.mapModule, "MenuMapIII.asi");
    g_cfg.legend = ReadInt("Legend", "Enabled", 1);
    {
        static const char* kLegKey[3] = { "OffRoadName", "RCName", "MartyName" };
        static const char* kLegDef[3] = { "Off-road", "RC Vehicles", "Marty Chonks" };
        for (int k = 0; k < 3; k++)
        {
            char tmp[128];
            ReadStr("Legend", kLegKey[k], kLegDef[k], tmp, sizeof(tmp));
            if (!tmp[0]) strcpy(tmp, kLegDef[k]);
            DecodeLegendText(tmp, g_cfg.legendName[k], 16);
        }
    }
    g_cfg.martyStartHour = ReadInt("Marty", "StartHour", 9);
    g_cfg.martyEndHour   = ReadInt("Marty", "EndHour", 19);
    g_cfg.log           = ReadInt("Log", "Log", 1);
    static const char* kFileKey[3] = { "OffRoadFile", "RCFile", "MartyFile" };
    static const char* kNameKey[3] = { "OffRoadName", "RCName", "MartyName" };
    static const char* kFileDef[3] = { "radar_offroad.txd", "radar_rc.txd", "radar_m.txd" };
    static const char* kNameDef[3] = { "radar_offroad", "radar_rc", "radar_m" };
    for (int k = 0; k < 3; k++)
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

// ---------------------------------------------------------------- acesso seguro
static bool SafeRead32(DWORD addr, DWORD* out)
{
    __try { *out = *(volatile DWORD*)addr; return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

// ---------------------------------------------------------------- tipos das funcoes do jogo
typedef void  (__cdecl* DrawBlips_t)(void);
typedef void  (__cdecl* Xform_t)(float* out, const float* in);
typedef void  (__cdecl* DrawRadarSprite_t)(int sprite, float x, float y, int alpha);
typedef void  (__cdecl* RenderStateSet_t)(int state, int value);
typedef void* (__cdecl* RwStreamOpen_t)(int type, int access, const void* data);
typedef int   (__cdecl* RwStreamClose_t)(void* stream, void* data);
typedef void* (__cdecl* RwStreamFindChunk_t)(void* stream, unsigned type, unsigned* len, unsigned* ver);
typedef void* (__cdecl* TxdStreamRead_t)(void* stream);
typedef void* (__cdecl* TxdGetCurrent_t)(void);
typedef void* (__cdecl* TxdSetCurrent_t)(void* dict);
typedef void  (__fastcall* SpriteSetTexture_t)(void* sprite, void* edxUnused, const char* name);   // thiscall, 1 arg

struct Sprite2d { void* texture; };      // CSprite2d (4 bytes: so o ponteiro da textura)

typedef void (__cdecl* Xform_t)(float* out, const float* in);
static DrawBlips_t g_origDrawBlips = NULL;
static Xform_t     g_origXform = NULL;
static Sprite2d    g_sprites[ICON_COUNT] = { { NULL }, { NULL }, { NULL } };
static bool        g_texOk[ICON_COUNT] = { false, false, false };
static int         g_texState = 0;       // 0 = ainda nao tentou carregar, 1 = tentou (veja g_texOk de cada icone)

static int IconOf(const Place& pl)
{
    if (pl.kind == KIND_MARTY) return ICON_MARTY;
    return pl.category == CAT_RC ? ICON_RC : ICON_OFFROAD;
}
static bool        g_dead = false;
static bool        g_loggedFirst = false;
static int         g_martyStageLogged = -1;
static bool        g_martyVisLogged = false;
static int         g_curLogged[3] = { -2, -2, -2 };

// Le o .txd ao lado do .asi e prepara o CSprite2d. Chamado so quando o radar esta sendo desenhado.
static bool LoadTexture(int icon)
{
    const char* txdFile = g_cfg.txdFile[icon];
    const char* texName = g_cfg.texName[icon];
    char path[MAX_PATH];
    if (strchr(txdFile, ':') || txdFile[0] == '\\' || txdFile[0] == '/')
        strcpy(path, txdFile);                    // caminho absoluto no .ini
    else
    {
        strcpy(path, g_dir);
        strcat(path, txdFile);
    }

    // O RwStreamOpen do jogo e usado em laco ate abrir; confere antes para nao travar se o arquivo nao existir.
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
        Log("ERRO: %s nao e um TXD valido (ou o formato nao e aceito pelo jogo).", path);
        return false;
    }

    void* old = ((TxdGetCurrent_t)ADDR_TXD_GETCUR)();
    ((TxdSetCurrent_t)ADDR_TXD_SETCUR)(dict);
    ((SpriteSetTexture_t)ADDR_SPRITE_SETTEX)(&g_sprites[icon], NULL, texName);
    ((TxdSetCurrent_t)ADDR_TXD_SETCUR)(old);

    if (!g_sprites[icon].texture)
    {
        Log("ERRO: a textura \"%s\" nao existe em %s", texName, path);
        return false;
    }
    Log("textura \"%s\" carregada de %s", texName, path);
    return true;
}

// ---------------------------------------------------------------- regras do Marty Chonks
// Devolve true se o icone do Marty deve aparecer agora (mesmas regras do script do jogo).
static bool MartyVisible(int* stage)
{
    *stage = 0;
    DWORD misty = 0, m1 = 0, m2 = 0, m3 = 0, m4 = 0;
    if (!g_cfg.ignoreRequirements && (!SafeRead32(ADDR_SCRIPTSPACE + VAR_MISTY_DONE, &misty) || misty != 1))
        return false;                                  // o Marty ainda nao foi liberado
    SafeRead32(ADDR_SCRIPTSPACE + VAR_MEAT1_DONE, &m1);
    SafeRead32(ADDR_SCRIPTSPACE + VAR_MEAT2_DONE, &m2);
    SafeRead32(ADDR_SCRIPTSPACE + VAR_MEAT3_DONE, &m3);
    SafeRead32(ADDR_SCRIPTSPACE + VAR_MEAT4_DONE, &m4);
    if (m4 == 1)
        return false;                                  // as quatro missoes terminadas: some de vez
    // proxima missao disponivel: 1 = The Crook, 2 = The Thieves, 3 = The Wife, 4 = Her Lover
    *stage = (m1 != 1) ? 1 : (m2 != 1) ? 2 : (m3 != 1) ? 3 : 4;

    int hour = *(volatile BYTE*)ADDR_CLOCK_HOURS;      // hora do relogio do jogo
    return hour >= g_cfg.martyStartHour && hour < g_cfg.martyEndHour;
}

// ---------------------------------------------------------------- ordem das missoes (Off-Road e RC)
static bool IsDone(DWORD var)
{
    DWORD v = 0;
    return SafeRead32(ADDR_SCRIPTSPACE + var, &v) && v == 1;
}

// Indice (em g_places) da missao atual da categoria: a primeira, na ordem da tabela, ainda nao completada
// (missoes completadas fora de ordem sao puladas). Devolve -1 se todas foram completadas.
static int CurrentOfCategory(int cat)
{
    for (int i = 0; i < PLACE_COUNT; i++)
        if (g_places[i].category == cat && !IsDone(g_places[i].doneVar))
            return i;
    return -1;
}

// Todas as missoes da categoria ja foram completadas?
static bool AllDone(int cat)
{
    for (int i = 0; i < PLACE_COUNT; i++)
        if (g_places[i].category == cat && !IsDone(g_places[i].doneVar))
            return false;
    return true;
}

// A missao ja pode ser feita? (Last Requests / A Drop in the Ocean)
static bool GateOpen(const Place& pl)
{
    return g_cfg.ignoreRequirements || pl.gateVar == 0 || IsDone(pl.gateVar);
}

// ---------------------------------------------------------------- desenho
// Condicoes gerais (valem para o radar e para o mapa do menu).
static bool GlobalVisible()
{
    if (g_cfg.hideOnMission)
    {
        // o script so inicia essas missoes fora de missao: com o jogador em missao o icone some
        DWORD off = 0, v = 0;
        if (SafeRead32(ADDR_ONMISSION_OFF, &off) && off != 0 && SafeRead32(ADDR_SCRIPTSPACE + off, &v) && v == 1)
            return false;
    }
    if (g_cfg.requireExchange && !g_cfg.ignoreRequirements && !IsDone(VAR_EXCHANGE_DONE))
        return false;
    return true;
}

// Missao atual de cada categoria (a primeira nao completada): so ela fica presa na borda do radar.
static void ComputeCurrent(int current[3])
{
    current[0] = current[1] = current[2] = -1;
    for (int c = CAT_OFFROAD; c <= CAT_RC; c++)
    {
        current[c] = CurrentOfCategory(c);
        int shown = (current[c] >= 0 && GateOpen(g_places[current[c]])) ? current[c] : -1;
        if (shown != g_curLogged[c])
        {
            g_curLogged[c] = shown;
            Log("%s: missao presa na borda = %s", c == CAT_OFFROAD ? "Off-Road" : "RC",
                shown >= 0 ? g_places[shown].name : "(nenhuma: todas completas ou bloqueada)");
        }
    }
}

// Este local deve ter icone agora? forceEdge = true se ele deve ficar preso na borda do radar.
static bool PlaceShown(int i, const int current[3], bool* forceEdge)
{
    const Place& pl = g_places[i];
    *forceEdge = false;
    if (!pl.enabled)
        return false;

    if (pl.category != CAT_NONE)
    {
        if (g_cfg.hideCompleted == 1 && IsDone(pl.doneVar))
            return false;                          // missao completada: sem icone
        if (g_cfg.hideCompleted == 2 && IsDone(pl.doneVar) && !AllDone(pl.category))
            return false;                          // completada some; quando todas da categoria estao completas, voltam
        if (!GateOpen(pl))
            return false;                          // ainda bloqueada (Last Requests / A Drop in the Ocean)
        if (g_cfg.edgeMode == 2 && current[pl.category] == i)
            *forceEdge = true;                     // a primeira nao completada fica presa na borda do radar
    }

    if (pl.kind == KIND_MARTY)
    {
        int stage = 0;
        bool vis = MartyVisible(&stage);
        if (stage != g_martyStageLogged || vis != g_martyVisLogged)
        {
            g_martyStageLogged = stage; g_martyVisLogged = vis;
            static const char* names[] = { "(nenhuma)", "The Crook", "The Thieves", "The Wife", "Her Lover" };
            Log("Marty Chonks: proxima missao = %s, icone %s (hora do jogo %d)", names[stage],
                vis ? "visivel" : "oculto", (int)*(volatile BYTE*)ADDR_CLOCK_HOURS);
        }
        if (!vis)
            return false;
        if (g_cfg.edgeMode >= 1)
            *forceEdge = true;                     // o icone do Marty (so da missao atual) fica preso na borda
    }
    return true;
}

static void DrawExtraIcons()
{
    // as mesmas condicoes que o CRadar::DrawBlips confere logo no inicio
    if (*(volatile BYTE*)ADDR_RADAR_FLAG_A == 1 || *(volatile BYTE*)ADDR_RADAR_FLAG_B == 0)
        return;

    if (g_texState == 0)
    {
        g_texState = 1;
        for (int k = 0; k < ICON_COUNT; k++)
            g_texOk[k] = LoadTexture(k);
    }
    if (!g_texOk[0] && !g_texOk[1] && !g_texOk[2])
        return;

    if (!GlobalVisible())
        return;

    if (!g_loggedFirst)
    {
        g_loggedFirst = true;
        Log("primeiro desenho do radar.");
    }

    int current[3];
    ComputeCurrent(current);

    bool statesSet = false;
    DWORD* table = (DWORD*)ADDR_SPRITE_TABLE;

    for (int i = 0; i < PLACE_COUNT; i++)
    {
        const Place& pl = g_places[i];
        bool forceEdge = false;
        if (!g_texOk[IconOf(pl)] || !PlaceShown(i, current, &forceEdge))
            continue;

        float in[2] = { pl.x, pl.y };
        float p[2];
        ((Xform_t)ADDR_XFORM_WORLD)(p, in);

        float d2 = p[0] * p[0] + p[1] * p[1];
        if (d2 > 1.0f)
        {
            if (g_cfg.edgeMode != 3 && !forceEdge)
                continue;                          // fora do alcance do radar: nao desenha
            float d = sqrtf(d2);
            p[0] /= d; p[1] /= d;                  // gruda na borda do radar, como os blips do jogo
        }

        float scr[2];
        ((Xform_t)ADDR_XFORM_SCREEN)(scr, p);

        if (!statesSet)
        {
            statesSet = true;
            RenderStateSet_t rs = (RenderStateSet_t)ADDR_RENDERSTATESET;   // os mesmos do inicio do DrawBlips
            rs(8, 0); rs(6, 0); rs(12, 1); rs(10, 5); rs(11, 6); rs(14, 0);
        }

        // DrawRadarSprite le o CSprite2d em RadarSprites[sprite]; a posicao 0 e NULL no jogo, entao usamos ela
        // so durante esta chamada e restauramos em seguida.
        DWORD saved = table[0];
        table[0] = (DWORD)&g_sprites[IconOf(pl)];
        __try { ((DrawRadarSprite_t)ADDR_DRAWSPRITE)(0, scr[0], scr[1], 255); }
        __finally { table[0] = saved; }
    }
}

// ---------------------------------------------------------------- mapa do menu (Interactive Menu Map, MenuMapIII.asi)
// O MenuMapIII.asi (build analisado: ImageBase 0x10000000, 392 KB) desenha os blips do jogo no mapa com a funcao
// MenuMap::DrawBlips (RVA 0x1B9C0, thiscall, sem argumentos), chamada em RVA 0x1E6AF. Ela percorre as 32 entradas
// (0x30 bytes) do array de blips do jogo, apontado por uma variavel interna (RVA 0x61314), e busca o CSprite2d na tabela
// RadarSprites apontada por outra (RVA 0x604C0). O mod desvia essa chamada: depois da original, chama a funcao de novo
// com um array de blips FALSOS (um por icone visivel, tipo coordenada, sprite 1) e uma tabela de sprites propria onde
// o sprite 1 e o nosso CSprite2d. Assim o icone usa a mesma conversao de coordenadas, zoom, arrasto e tamanho dos
// outros icones do mapa. Durante essa segunda passada a legenda ([this+0x3C]) e o bloco [this+0x18] ficam desligados,
// e a tabela propria nao tem o sprite 4 (centro), entao o marcador do jogador nao e redesenhado.
// Campos do blip lidos pela funcao: +0x04 tipo (4 = coordenada), +0x14/+0x18/+0x1C posicao, +0x23 em uso,
// +0x2A exibicao (>= 2), +0x2C sprite.
static const DWORD MM_RVA_CALL      = 0x1E6AF;
static const DWORD MM_RVA_FUNC      = 0x1B9C0;
static const DWORD MM_RVA_TRACEPTR  = 0x61314;
static const DWORD MM_RVA_SPRITEPTR = 0x604C0;
static const DWORD MM_OFF_BLOCK18   = 0x18;
static const DWORD MM_OFF_LEGEND    = 0x3C;
static const DWORD GAME_RADARTRACE  = 0x006ED5E0;   // CRadar::ms_RadarTrace (gta3.exe 1.0)

typedef void (__fastcall* MapDraw_t)(void* self, void* edxUnused);
static MapDraw_t g_origMapDraw = NULL;
static BYTE*     g_mmBase = NULL;
static int       g_mapState = 0;        // 0 = ainda nao instalou, 1 = instalado, -1 = desistiu
static int       g_mapTick = 0;
static int       g_mapAttempts = 0;
static bool      g_mapDead = false;
static bool      g_mapLoggedFirst = false;
static BYTE      g_fakeBlips[0x600];
static DWORD     g_fakeSprites[21];
static DWORD     g_extSprites[32];       // copia da tabela de sprites do jogo + ids de legenda 21 (Off-road), 22 (RC) e 23 (Marty)
static const int MM_LEGEND_ID0  = 21;    // id de legenda da categoria Off-road; RC = 22
static const DWORD MM_RVA_LEGENDREG = 0x1B7D0;   // registra um id na legenda (stdcall: id, ponteiro RGBA)
static const DWORD MM_OFF_STRTAB    = 0x40;      // tabela de textos (std::string de 0x18 bytes por id)
static const DWORD MM_OFF_STRFLAG   = 0x3F;      // !=0: textos vem do .ini ([GXT])
typedef void (__stdcall* LegendReg_t)(int id, const BYTE* rgba);

// Escreve o nome da categoria (<= 15 caracteres, string pequena inline) na tabela de textos do Menu Map.
static void SetLegendString(BYTE* me, int id, const char* text)
{
    BYTE* e = me + MM_OFF_STRTAB + id * 0x18;
    DWORD cap = *(DWORD*)(e + 0x14);
    if (cap >= 16)
        return;                                  // alguem (ex.: LG_21 no MenuMapIII.ini) ja definiu um texto longo: respeita
    size_t n = strlen(text);
    if (n > 15) n = 15;
    memset(e, 0, 16);
    memcpy(e, text, n);
    *(DWORD*)(e + 0x10) = (DWORD)n;
    *(DWORD*)(e + 0x14) = 15;
}

static void DrawMapIcons(void* self)
{
    if (!g_cfg.mapIcons || g_texState != 1 || !GlobalVisible())
        return;

    int current[3];
    ComputeCurrent(current);

    BYTE* me = (BYTE*)self;
    DWORD* pTrace = (DWORD*)(g_mmBase + MM_RVA_TRACEPTR);
    DWORD* pSpr   = (DWORD*)(g_mmBase + MM_RVA_SPRITEPTR);

    // Uma passada por tipo de icone (carro, controle, M): em cada uma o sprite 1 da tabela propria e a textura do tipo.
    for (int icon = 0; icon < ICON_COUNT; icon++)
    {
        if (!g_texOk[icon])
            continue;

        memset(g_fakeBlips, 0, sizeof(g_fakeBlips));
        int n = 0;
        for (int i = 0; i < PLACE_COUNT && n < 32; i++)
        {
            if (IconOf(g_places[i]) != icon)
                continue;
            bool forceEdge = false;
            if (!PlaceShown(i, current, &forceEdge))
                continue;
            BYTE* b = g_fakeBlips + n * 0x30;
            *(DWORD*)(b + 0x04) = 4;                  // tipo: coordenada
            *(float*)(b + 0x14) = g_places[i].x;
            *(float*)(b + 0x18) = g_places[i].y;
            *(float*)(b + 0x1C) = 0.0f;
            *(BYTE*)(b + 0x23)  = 1;                  // em uso
            *(WORD*)(b + 0x2A)  = 2;                  // exibir no mapa
            *(WORD*)(b + 0x2C)  = 1;                  // sprite 1 da tabela propria
            n++;
        }
        if (n == 0)
            continue;

        if (g_cfg.legend && icon < 3)
        {
            static const BYTE white[4] = { 255, 255, 255, 255 };
            int lid = MM_LEGEND_ID0 + icon;
            g_extSprites[lid] = (DWORD)&g_sprites[icon];
            SetLegendString(me, lid, g_cfg.legendName[icon]);
            ((LegendReg_t)(g_mmBase + MM_RVA_LEGENDREG))(lid, white);
        }

        memset(g_fakeSprites, 0, sizeof(g_fakeSprites));
        g_fakeSprites[1] = (DWORD)&g_sprites[icon];

        DWORD savedTrace = *pTrace, savedSpr = *pSpr;
        DWORD savedBlock = *(DWORD*)(me + MM_OFF_BLOCK18);
        BYTE  savedLegend = me[MM_OFF_LEGEND];

        if (!g_mapLoggedFirst)
        {
            g_mapLoggedFirst = true;
            Log("mapa do menu: primeiro desenho de icones (tipo %d, %d icone(s)).", icon, n);
        }

        *pTrace = (DWORD)g_fakeBlips;
        *pSpr = (DWORD)g_fakeSprites;
        *(DWORD*)(me + MM_OFF_BLOCK18) = 0;
        me[MM_OFF_LEGEND] = 0;
        __try { g_origMapDraw(self, NULL); }
        __finally
        {
            *pTrace = savedTrace;
            *pSpr = savedSpr;
            *(DWORD*)(me + MM_OFF_BLOCK18) = savedBlock;
            me[MM_OFF_LEGEND] = savedLegend;
        }
    }
}

static void __fastcall hkMapDraw(void* self, void* edxUnused)
{
    g_origMapDraw(self, NULL);
    if (!g_mapDead)
    {
        __try { DrawMapIcons(self); }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            g_mapDead = true;
            Log("ERRO: excecao ao desenhar no mapa do menu; icones do mapa desativados nesta sessao.");
        }
    }
}

// Tenta instalar o desvio no MenuMapIII.asi. Devolve false se ainda nao deu (tenta de novo depois).
static bool TryInstallMapHook()
{
    HMODULE hm = GetModuleHandleA(g_cfg.mapModule);
    if (!hm)
        return false;
    BYTE* base = (BYTE*)hm;

    // confere se e o build esperado antes de mexer em qualquer coisa
    static const BYTE funcSig[] = { 0x53, 0x8B, 0xDC, 0x83, 0xEC, 0x08, 0x83, 0xE4, 0xF0 };
    BYTE* site = base + MM_RVA_CALL;
    DWORD vTrace = 0, vSpr = 0;
    bool ok = false;
    __try
    {
        ok = site[0] == 0xE8 && memcmp(base + MM_RVA_FUNC, funcSig, sizeof(funcSig)) == 0;
        vTrace = *(DWORD*)(base + MM_RVA_TRACEPTR);
        vSpr   = *(DWORD*)(base + MM_RVA_SPRITEPTR);
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }

    if (!ok)
    {
        Log("mapa do menu: %s encontrado, mas nao e o build esperado (icones no mapa desativados).", g_cfg.mapModule);
        g_mapState = -1;
        return false;
    }
    if (vTrace == 0 || vSpr == 0)
        return false;                                   // o Menu Map ainda nao terminou de iniciar
    if (vTrace != GAME_RADARTRACE || vSpr != ADDR_SPRITE_TABLE)
    {
        Log("mapa do menu: ponteiros inesperados (%08lX / %08lX); icones no mapa desativados.",
            (unsigned long)vTrace, (unsigned long)vSpr);
        g_mapState = -1;
        return false;
    }

    int rel = *(int*)(site + 1);
    g_origMapDraw = (MapDraw_t)(site + 5 + rel);        // encadeia com quem ja tenha desviado essa chamada
    DWORD oldProt = 0;
    if (!VirtualProtect(site + 1, 4, PAGE_EXECUTE_READWRITE, &oldProt))
    {
        Log("mapa do menu: VirtualProtect falhou.");
        g_mapState = -1;
        return false;
    }
    *(int*)(site + 1) = (int)((BYTE*)&hkMapDraw - (site + 5));
    VirtualProtect(site + 1, 4, oldProt, &oldProt);
    FlushInstructionCache(GetCurrentProcess(), site, 5);

    // Tabela de sprites propria (copia da do jogo, com 2 ids a mais): a legenda do Menu Map desenha o icone de cada
    // linha por esta tabela. Aponta o Menu Map para ela de forma permanente (so a variavel em memoria; o .asi nao e alterado).
    memset(g_extSprites, 0, sizeof(g_extSprites));
    memcpy(g_extSprites, (void*)ADDR_SPRITE_TABLE, 21 * sizeof(DWORD));
    *(DWORD*)(base + MM_RVA_SPRITEPTR) = (DWORD)g_extSprites;

    g_mmBase = base;
    g_mapState = 1;
    Log("mapa do menu: icones ligados ao %s (base %p).", g_cfg.mapModule, (void*)base);
    return true;
}

// Desenha os icones do mod (e tenta ligar o mapa do menu). Chamado dentro do DrawBlips, ANTES dos blips do jogo.
static void RunBeforeBlips(void)
{
    if (g_cfg.mapIcons && g_mapState == 0 && (g_mapTick++ % 120) == 1 && g_mapAttempts < 20)
    {
        g_mapAttempts++;
        __try { TryInstallMapHook(); }
        __except (EXCEPTION_EXECUTE_HANDLER) { g_mapState = -1; Log("mapa do menu: erro ao instalar o desvio."); }
        if (g_mapState == 0 && g_mapAttempts == 20)
            Log("mapa do menu: %s nao encontrado; icones no mapa desativados.", g_cfg.mapModule);
    }
    if (!g_dead)
    {
        __try { DrawExtraIcons(); }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            g_dead = true;
            Log("ERRO: excecao ao desenhar os icones; o mod foi desativado nesta sessao.");
        }
    }
}

// Caminho principal: desvia a chamada de CRadar::TransformRadarPointToScreenSpace que o DrawBlips faz logo no inicio
// (0x004A436D, antes do laco dos blips). Como isso acontece DENTRO do DrawBlips, os icones do mod sao desenhados
// depois de qualquer coisa que outro mod (ex.: GTA3RadarIcons, icones de loja) desenhe ANTES de chamar o DrawBlips
// e antes dos blips do jogo: ficam POR CIMA dos icones de loja e no mesmo nivel dos icones de missao, e por baixo dos
// objetivos e do marcador do jogador. Independe da ordem de carregamento dos .asi.
static void __cdecl hkEarlyXform(float* out, const float* in)
{
    g_origXform(out, in);
    RunBeforeBlips();
}

// Plano B (so se o desvio acima nao puder ser instalado): desvia o call do DrawBlips e desenha antes dele.
static void __cdecl hkDrawBlips(void)
{
    RunBeforeBlips();
    g_origDrawBlips();
}

static const DWORD ADDR_EARLY_XFORM_CALL = 0x004A436D;   // dentro do DrawBlips: call 0x004A5040 (antes dos blips)

static bool InstallEarlyHook()
{
    BYTE* site = (BYTE*)ADDR_EARLY_XFORM_CALL;
    DWORD old = 0;
    if (site[0] != 0xE8)
    {
        Log("desvio interno: 0x%08X nao e um 'call' (byte 0x%02X); usando o desvio externo.", (unsigned)ADDR_EARLY_XFORM_CALL, site[0]);
        return false;
    }
    DWORD target = ADDR_EARLY_XFORM_CALL + 5 + *(int*)(site + 1);
    if (!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &old))
    {
        Log("desvio interno: VirtualProtect falhou (erro %lu); usando o desvio externo.", (unsigned long)GetLastError());
        return false;
    }
    g_origXform = (Xform_t)target;
    *(int*)(site + 1) = (int)((DWORD)&hkEarlyXform - (ADDR_EARLY_XFORM_CALL + 5));
    VirtualProtect(site, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), site, 5);
    Log("desvio interno instalado em 0x%08X (destino original 0x%08X%s): icones desenhados dentro do DrawBlips, acima dos icones de loja.",
        (unsigned)ADDR_EARLY_XFORM_CALL, (unsigned)target, target == ADDR_XFORM_SCREEN ? "" : ", ja desviado por outro mod");
    return true;
}

// troca o destino do "call CRadar::DrawBlips" (encadeia com outro mod que ja tenha desviado essa chamada)
static bool InstallHook()
{
    if (InstallEarlyHook())
        return true;
    BYTE* site = (BYTE*)ADDR_DRAWBLIPS_CALL;
    DWORD old = 0;
    if (!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &old))
    {
        Log("ERRO: VirtualProtect falhou em 0x%08X (erro %lu)", (unsigned)ADDR_DRAWBLIPS_CALL, (unsigned long)GetLastError());
        return false;
    }
    if (site[0] != 0xE8)
    {
        Log("ERRO: 0x%08X nao e um 'call' (byte 0x%02X). Mod NAO ativado.", (unsigned)ADDR_DRAWBLIPS_CALL, site[0]);
        VirtualProtect(site, 5, old, &old);
        return false;
    }
    DWORD target = ADDR_DRAWBLIPS_CALL + 5 + *(int*)(site + 1);
    g_origDrawBlips = (DrawBlips_t)target;
    *(int*)(site + 1) = (int)((DWORD)&hkDrawBlips - (ADDR_DRAWBLIPS_CALL + 5));
    VirtualProtect(site, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), site, 5);
    Log("hook instalado em 0x%08X (destino original 0x%08X%s).", (unsigned)ADDR_DRAWBLIPS_CALL, (unsigned)target,
        target == 0x004A42F0 ? ", CRadar::DrawBlips" : ", ja desviado por outro mod");
    return true;
}

static void Init()
{
    g_t0 = GetTickCount();
    BuildPaths();
    LoadConfig();

    BYTE* base = (BYTE*)GetModuleHandleA(NULL);
    IMAGE_DOS_HEADER* dos = (IMAGE_DOS_HEADER*)base;
    IMAGE_NT_HEADERS* nt = (IMAGE_NT_HEADERS*)(base + dos->e_lfanew);

    if (g_cfg.log)
    {
        FILE* f = fopen(g_logPath, "w");
        if (f) fclose(f);
        SYSTEMTIME st;
        GetLocalTime(&st);
        Log("=== GTA3SideMissionIcons.asi iniciado em %04d-%02d-%02d %02d:%02d:%02d ===", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
        Log("exe: EntryPointRVA=0x%X %s", (unsigned)nt->OptionalHeader.AddressOfEntryPoint,
            nt->OptionalHeader.AddressOfEntryPoint == EXE_ENTRY_RVA ? "(gta3.exe 1.0 confere)" : "(ATENCAO: nao parece o gta3.exe 1.0)");
        Log("ini: %s (%s)", g_iniPath, GetFileAttributesA(g_iniPath) == INVALID_FILE_ATTRIBUTES ? "NAO ENCONTRADO - usando valores padrao" : "ok");
        Log("[Settings] Enabled=%d HideDuringMission=%d EdgeMode=%d HideCompleted=%d",
            g_cfg.enabled, g_cfg.hideOnMission, g_cfg.edgeMode, g_cfg.hideCompleted);
        Log("texturas: Off-Road=%s/%s RC=%s/%s Marty=%s/%s", g_cfg.txdFile[0], g_cfg.texName[0],
            g_cfg.txdFile[1], g_cfg.texName[1], g_cfg.txdFile[2], g_cfg.texName[2]);
        Log("[Marty] das %dh ate %dh (hora >= inicio e < fim)", g_cfg.martyStartHour, g_cfg.martyEndHour);
    }

    if (nt->OptionalHeader.AddressOfEntryPoint != EXE_ENTRY_RVA)
    {
        Log("Executavel diferente do gta3.exe 1.0: o mod NAO foi ativado.");
        return;
    }
    if (!g_cfg.enabled)
    {
        Log("Enabled=0: mod desligado.");
        return;
    }
    if (InstallHook())
        Log("inicializacao concluida.");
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
