#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <ctype.h>
#include <vector>
#include <string>

#include <orbis/libkernel.h>
#include <orbis/Sysmodule.h>
#include <orbis/UserService.h>
#include <orbis/Pad.h>
#include <orbis/Net.h>
#include <orbis/Ssl.h>
#include <orbis/Http.h>

#include <EGL/egl.h>
#include <GLES2/gl2.h>

static FILE* g_log = nullptr;
static inline void gh_log(const char* msg) {
    if (!g_log) g_log = fopen("/data/github_ps4_log.txt", "w");
    if (g_log) { fprintf(g_log, "%s\n", msg); fflush(g_log); }
}

struct RepoItem {
    std::string name;
    std::string desc;
    std::string lang;
    int stars = 0;
};

static inline void draw_rect(int x, int y_top, int w, int h, float r, float g, float b) {
    int y_gl = 1080 - (y_top + h);
    if (y_gl < 0) { h += y_gl; y_gl = 0; }
    if (w <= 0 || h <= 0) return;
    glScissor(x, y_gl, w, h);
    glClearColor(r, g, b, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
}

static void get_glyph_rows(char c, uint8_t rows[7]) {
    memset(rows, 0, 7);
    c = (char)toupper((unsigned char)c);
    switch (c) {
        case 'A': rows[0]=0x0E;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1F;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11; break;
        case 'B': rows[0]=0x1E;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1E;rows[4]=0x11;rows[5]=0x11;rows[6]=0x1E; break;
        case 'C': rows[0]=0x0E;rows[1]=0x11;rows[2]=0x10;rows[3]=0x10;rows[4]=0x10;rows[5]=0x11;rows[6]=0x0E; break;
        case 'D': rows[0]=0x1E;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x11;rows[6]=0x1E; break;
        case 'E': rows[0]=0x1F;rows[1]=0x10;rows[2]=0x10;rows[3]=0x1E;rows[4]=0x10;rows[5]=0x10;rows[6]=0x1F; break;
        case 'F': rows[0]=0x1F;rows[1]=0x10;rows[2]=0x10;rows[3]=0x1E;rows[4]=0x10;rows[5]=0x10;rows[6]=0x10; break;
        case 'G': rows[0]=0x0E;rows[1]=0x11;rows[2]=0x10;rows[3]=0x17;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0E; break;
        case 'H': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1F;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11; break;
        case 'I': rows[0]=0x0E;rows[1]=0x04;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x0E; break;
        case 'J': rows[0]=0x07;rows[1]=0x02;rows[2]=0x02;rows[3]=0x02;rows[4]=0x12;rows[5]=0x12;rows[6]=0x0C; break;
        case 'K': rows[0]=0x11;rows[1]=0x12;rows[2]=0x14;rows[3]=0x18;rows[4]=0x14;rows[5]=0x12;rows[6]=0x11; break;
        case 'L': rows[0]=0x10;rows[1]=0x10;rows[2]=0x10;rows[3]=0x10;rows[4]=0x10;rows[5]=0x10;rows[6]=0x1F; break;
        case 'M': rows[0]=0x11;rows[1]=0x1B;rows[2]=0x15;rows[3]=0x11;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11; break;
        case 'N': rows[0]=0x11;rows[1]=0x19;rows[2]=0x15;rows[3]=0x13;rows[4]=0x11;rows[5]=0x11;rows[6]=0x11; break;
        case 'O': rows[0]=0x0E;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0E; break;
        case 'P': rows[0]=0x1E;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1E;rows[4]=0x10;rows[5]=0x10;rows[6]=0x10; break;
        case 'Q': rows[0]=0x0E;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x15;rows[5]=0x12;rows[6]=0x0D; break;
        case 'R': rows[0]=0x1E;rows[1]=0x11;rows[2]=0x11;rows[3]=0x1E;rows[4]=0x14;rows[5]=0x12;rows[6]=0x11; break;
        case 'S': rows[0]=0x0F;rows[1]=0x10;rows[2]=0x10;rows[3]=0x0E;rows[4]=0x01;rows[5]=0x01;rows[6]=0x1E; break;
        case 'T': rows[0]=0x1F;rows[1]=0x04;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x04; break;
        case 'U': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0E; break;
        case 'V': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x11;rows[4]=0x11;rows[5]=0x0A;rows[6]=0x04; break;
        case 'W': rows[0]=0x11;rows[1]=0x11;rows[2]=0x11;rows[3]=0x15;rows[4]=0x15;rows[5]=0x1B;rows[6]=0x11; break;
        case 'X': rows[0]=0x11;rows[1]=0x11;rows[2]=0x0A;rows[3]=0x04;rows[4]=0x0A;rows[5]=0x11;rows[6]=0x11; break;
        case 'Y': rows[0]=0x11;rows[1]=0x11;rows[2]=0x0A;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x04; break;
        case 'Z': rows[0]=0x1F;rows[1]=0x01;rows[2]=0x02;rows[3]=0x04;rows[4]=0x08;rows[5]=0x10;rows[6]=0x1F; break;
        case '0': rows[0]=0x0E;rows[1]=0x11;rows[2]=0x13;rows[3]=0x15;rows[4]=0x19;rows[5]=0x11;rows[6]=0x0E; break;
        case '1': rows[0]=0x04;rows[1]=0x0C;rows[2]=0x04;rows[3]=0x04;rows[4]=0x04;rows[5]=0x04;rows[6]=0x0E; break;
        case '2': rows[0]=0x0E;rows[1]=0x11;rows[2]=0x01;rows[3]=0x06;rows[4]=0x08;rows[5]=0x10;rows[6]=0x1F; break;
        case '3': rows[0]=0x1E;rows[1]=0x01;rows[2]=0x01;rows[3]=0x0E;rows[4]=0x01;rows[5]=0x01;rows[6]=0x1E; break;
        case '4': rows[0]=0x02;rows[1]=0x06;rows[2]=0x0A;rows[3]=0x12;rows[4]=0x1F;rows[5]=0x02;rows[6]=0x02; break;
        case '5': rows[0]=0x1F;rows[1]=0x10;rows[2]=0x1E;rows[3]=0x01;rows[4]=0x01;rows[5]=0x11;rows[6]=0x0E; break;
        case '6': rows[0]=0x0E;rows[1]=0x10;rows[2]=0x10;rows[3]=0x1E;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0E; break;
        case '7': rows[0]=0x1F;rows[1]=0x01;rows[2]=0x02;rows[3]=0x04;rows[4]=0x08;rows[5]=0x08;rows[6]=0x08; break;
        case '8': rows[0]=0x0E;rows[1]=0x11;rows[2]=0x11;rows[3]=0x0E;rows[4]=0x11;rows[5]=0x11;rows[6]=0x0E; break;
        case '9': rows[0]=0x0E;rows[1]=0x11;rows[2]=0x11;rows[3]=0x0F;rows[4]=0x01;rows[5]=0x01;rows[6]=0x0E; break;
        case '-': rows[3]=0x1F; break;
        case '_': rows[6]=0x1F; break;
        case '.': rows[6]=0x04; break;
        case ':': rows[2]=0x04;rows[5]=0x04; break;
        case '/': rows[1]=0x01;rows[2]=0x02;rows[3]=0x04;rows[4]=0x08;rows[5]=0x10; break;
        case '+': rows[1]=0x04;rows[2]=0x04;rows[3]=0x1F;rows[4]=0x04;rows[5]=0x04; break;
        case '*': rows[1]=0x15;rows[2]=0x0E;rows[3]=0x1F;rows[4]=0x0E;rows[5]=0x15; break;
        default: break;
    }
}

static void draw_text(int x, int y, int scale, const char* txt, float r, float g, float b) {
    if (!txt) return;
    int cx = x;
    for (size_t i = 0; txt[i]; i++) {
        if (txt[i] == '\n') { y += 9 * scale; cx = x; continue; }
        uint8_t rows[7];
        get_glyph_rows(txt[i], rows);
        for (int row = 0; row < 7; row++) {
            uint8_t bits = rows[row];
            if (!bits) continue;
            int col = 0;
            while (col < 5) {
                if (bits & (0x10 >> col)) {
                    int start = col;
                    while (col < 5 && (bits & (0x10 >> col))) col++;
                    draw_rect(cx + start * scale, y + row * scale, (col - start) * scale, scale, r, g, b);
                } else {
                    col++;
                }
            }
        }
        cx += 6 * scale;
    }
}

static std::string json_extract_str(const std::string& obj, const char* key) {
    std::string pat = std::string("\"") + key + "\":\"";
    size_t pos = obj.find(pat);
    if (pos == std::string::npos) return "";
    pos += pat.size();
    std::string out;
    while (pos < obj.size() && obj[pos] != '"') {
        if (obj[pos] == '\\' && pos + 1 < obj.size()) pos++;
        out.push_back(obj[pos++]);
    }
    return out;
}

static int json_extract_int(const std::string& obj, const char* key) {
    std::string pat = std::string("\"") + key + "\":";
    size_t pos = obj.find(pat);
    if (pos == std::string::npos) return 0;
    pos += pat.size();
    return atoi(obj.c_str() + pos);
}

static void parse_repos(const std::string& json, std::vector<RepoItem>& repos) {
    repos.clear();
    size_t pos = 0;
    while (repos.size() < 20) {
        size_t namePos = json.find("\"name\":\"", pos);
        if (namePos == std::string::npos) break;
        size_t blockEnd = json.find("\"forks_count\"", namePos);
        if (blockEnd == std::string::npos) blockEnd = std::min(json.size(), namePos + 2000);
        std::string chunk = json.substr(namePos, blockEnd - namePos);
        RepoItem item;
        item.name = json_extract_str(chunk, "name");
        item.desc = json_extract_str(chunk, "description");
        item.lang = json_extract_str(chunk, "language");
        item.stars = json_extract_int(chunk, "stargazers_count");
        if (!item.name.empty()) repos.push_back(item);
        pos = blockEnd;
    }
}

static std::string fetch_github_repos(const char* username, std::string& statusOut) {
    gh_log("fetch: sceNetInit");
    sceNetInit();
    int poolId = sceNetPoolCreate("ghpool", 16384, 0);
    if (poolId < 0) { statusOut = "NET POOL ERR"; gh_log("fetch: pool err"); return ""; }
    gh_log("fetch: sceSslInit");
    int sslId = sceSslInit(262144);
    gh_log("fetch: sceHttpInit");
    int httpId = sceHttpInit(poolId, sslId > 0 ? sslId : 0, 49152);
    if (httpId < 0) { statusOut = "HTTP INIT ERR"; gh_log("fetch: http init err"); return ""; }

    int tmplId = sceHttpCreateTemplate(httpId, "GitHub-PS4/1.0", ORBIS_HTTP_VERSION_1_1, 1);
    if (tmplId < 0) { statusOut = "TMPL ERR"; sceHttpTerm(httpId); return ""; }

    char url[256];
    snprintf(url, sizeof(url), "https://api.github.com/users/%s/repos?sort=updated&per_page=15", username);
    int connId = sceHttpCreateConnectionWithURL(tmplId, url, 1);
    if (connId < 0) { statusOut = "CONN ERR"; sceHttpDeleteTemplate(tmplId); sceHttpTerm(httpId); return ""; }

    int reqId = sceHttpCreateRequestWithURL(connId, ORBIS_METHOD_GET, url, 0);
    if (reqId < 0) { statusOut = "REQ ERR"; sceHttpDeleteConnection(connId); sceHttpDeleteTemplate(tmplId); sceHttpTerm(httpId); return ""; }

    sceHttpAddRequestHeader(reqId, "Accept", "application/vnd.github+json", 0);
    gh_log("fetch: sceHttpSendRequest");
    int sendRet = sceHttpSendRequest(reqId, nullptr, 0);
    if (sendRet < 0) {
        char buf[64];
        snprintf(buf, sizeof(buf), "SEND ERR 0x%08X", (unsigned)sendRet);
        statusOut = buf;
        gh_log(buf);
        sceHttpDeleteRequest(reqId); sceHttpDeleteConnection(connId); sceHttpDeleteTemplate(tmplId); sceHttpTerm(httpId);
        return "";
    }

    int code = 0;
    sceHttpGetStatusCode(reqId, &code);
    std::string body;
    char buf[4096];
    while (true) {
        int rd = sceHttpReadData(reqId, buf, sizeof(buf));
        if (rd <= 0) break;
        body.append(buf, rd);
        if (body.size() > 262144) break;
    }

    char st[64];
    snprintf(st, sizeof(st), "HTTP %d (%d BYTES)", code, (int)body.size());
    statusOut = st;
    gh_log(st);

    sceHttpDeleteRequest(reqId);
    sceHttpDeleteConnection(connId);
    sceHttpDeleteTemplate(tmplId);
    sceHttpTerm(httpId);
    return body;
}

static void github_ui_run() {
    gh_log("github_ui_run start");
    EGLDisplay dpy = eglGetCurrentDisplay();
    EGLSurface sfc = eglGetCurrentSurface(EGL_DRAW);
    if (dpy == EGL_NO_DISPLAY || sfc == EGL_NO_SURFACE) {
        gh_log("EGL_NO_DISPLAY or EGL_NO_SURFACE!");
        return;
    }
    gh_log("EGL context active ok");

#ifdef ORBIS_SYSMODULE_INTERNAL_USER_SERVICE
    sceSysmoduleLoadModuleInternal(ORBIS_SYSMODULE_INTERNAL_USER_SERVICE);
#endif
#ifdef ORBIS_SYSMODULE_INTERNAL_PAD
    sceSysmoduleLoadModuleInternal(ORBIS_SYSMODULE_INTERNAL_PAD);
#endif
#ifdef ORBIS_SYSMODULE_INTERNAL_NET
    sceSysmoduleLoadModuleInternal(ORBIS_SYSMODULE_INTERNAL_NET);
#endif
#ifdef ORBIS_SYSMODULE_INTERNAL_SSL
    sceSysmoduleLoadModuleInternal(ORBIS_SYSMODULE_INTERNAL_SSL);
#endif
#ifdef ORBIS_SYSMODULE_INTERNAL_HTTP
    sceSysmoduleLoadModuleInternal(ORBIS_SYSMODULE_INTERNAL_HTTP);
#endif
    gh_log("sysmodules loaded");
    int usRet = sceUserServiceInitialize(nullptr);
    char lb[64]; snprintf(lb, sizeof(lb), "userservice=0x%X", (unsigned)usRet); gh_log(lb);
    int padInitRet = scePadInit();
    snprintf(lb, sizeof(lb), "padInit=0x%X", (unsigned)padInitRet); gh_log(lb);
    int32_t uid = 0;
    int uRet = sceUserServiceGetInitialUser(&uid);
    snprintf(lb, sizeof(lb), "getUser=0x%X uid=%d", (unsigned)uRet, (int)uid); gh_log(lb);
    int32_t pad = (uRet == 0) ? scePadOpen(uid, 0, 0, nullptr) : -1;
    snprintf(lb, sizeof(lb), "padOpen=%d", (int)pad); gh_log(lb);

    std::vector<RepoItem> repos;
    std::string status = "PRESS TRIANGLE TO LOAD";
    bool needFetch = false;
    int selected = 0;
    uint32_t prevButtons = 0;

    glEnable(GL_SCISSOR_TEST);
    gh_log("Entering UI loop");

    while (true) {
        if (needFetch) {
            needFetch = false;
            std::string json = fetch_github_repos("20091211mn", status);
            if (!json.empty()) parse_repos(json, repos);
            if (selected >= (int)repos.size()) selected = 0;
        }

        OrbisPadData pdata;
        if (pad >= 0 && scePadReadState(pad, &pdata) == 0) {
            uint32_t pressed = pdata.buttons & ~prevButtons;
            prevButtons = pdata.buttons;
            if (pressed & ORBIS_PAD_BUTTON_OPTIONS) break;
            if ((pressed & ORBIS_PAD_BUTTON_DOWN) && !repos.empty()) selected = (selected + 1) % (int)repos.size();
            if ((pressed & ORBIS_PAD_BUTTON_UP) && !repos.empty()) selected = (selected - 1 + (int)repos.size()) % (int)repos.size();
            if (pressed & ORBIS_PAD_BUTTON_TRIANGLE) { status = "LOADING..."; needFetch = true; }
        }

        glDisable(GL_SCISSOR_TEST);
        glClearColor(0.051f, 0.067f, 0.090f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glEnable(GL_SCISSOR_TEST);

        draw_rect(0, 0, 1920, 110, 0.086f, 0.106f, 0.133f);
        draw_rect(0, 110, 1920, 3, 0.188f, 0.212f, 0.239f);
        draw_text(70, 35, 5, "GITHUB PS4  -  USER: 20091211MN", 0.94f, 0.96f, 0.99f);
        draw_text(1220, 42, 3, status.c_str(), 0.34f, 0.65f, 1.0f);

        int startIdx = (selected / 6) * 6;
        int y = 145;
        if (repos.empty()) {
            draw_rect(80, 180, 1760, 180, 0.086f, 0.106f, 0.133f);
            draw_text(120, 230, 4, "GITHUB PS4 READY", 0.9f, 0.9f, 0.9f);
            draw_text(120, 290, 3, status.c_str(), 0.55f, 0.58f, 0.62f);
        } else {
            for (int i = startIdx; i < (int)repos.size() && i < startIdx + 6; i++) {
                if (i == selected) draw_rect(76, y - 4, 1768, 128, 0.22f, 0.55f, 0.98f);
                draw_rect(80, y, 1760, 120, 0.086f, 0.106f, 0.133f);
                draw_text(110, y + 24, 4, repos[i].name.c_str(), 0.345f, 0.651f, 1.0f);

                char meta[128];
                snprintf(meta, sizeof(meta), "* %d   %s", repos[i].stars,
                         repos[i].lang.empty() ? "TEXT" : repos[i].lang.c_str());
                draw_text(1450, y + 28, 3, meta, 0.85f, 0.70f, 0.25f);

                std::string d = repos[i].desc.empty() ? "NO DESCRIPTION" : repos[i].desc;
                if (d.size() > 64) d = d.substr(0, 61) + "...";
                draw_text(110, y + 72, 3, d.c_str(), 0.545f, 0.580f, 0.620f);
                y += 140;
            }
        }

        draw_rect(0, 1005, 1920, 75, 0.086f, 0.106f, 0.133f);
        draw_text(80, 1030, 3, "UP/DOWN: SELECT   TRIANGLE: FETCH REPOS   OPTIONS: EXIT", 0.6f, 0.65f, 0.7f);

        eglSwapBuffers(dpy, sfc);
    }

    if (pad >= 0) scePadClose(pad);
    exit(0);
}
