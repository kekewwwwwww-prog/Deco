// ============================================================
//  NEON DECO - mod Geode untuk editor Geometry Dash
//  Pilih block -> tekan DECO -> atur Glow / Orb / Acak -> PILIH
// ============================================================
#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

#include <cmath>
#include <random>
#include <set>
#include <tuple>
#include <vector>

using namespace geode::prelude;

namespace neon {

    // ---------- DATA STYLE ----------
    enum Kind { Dot = 0, Bar = 1, Orb = 2, Halo = 3 };

    struct Piece {
        float dx, dy, sx, sy, rot;
        int kind;
        int ch; // color channel
    };

    struct Style {
        const char* name;
        ccColor3B color; // warna kartu di UI
        int ch1;         // channel warna utama
        int ch2;         // channel warna kedua
    };

    // Channel: 1005 = P1, 1006 = P2, 1011 = putih, 1012 = lighter
    static const std::vector<Style>& styles() {
        static const std::vector<Style> s = {
            {"Neon Ring",    {0, 255, 240},   1005, 1006},
            {"Neon Frame",   {255, 0, 200},   1006, 1011},
            {"Cyber Grid",   {120, 255, 0},   1005, 1011},
            {"Starburst",    {255, 230, 0},   1011, 1005},
            {"Diamond Dust", {160, 90, 255},  1006, 1005},
            {"Pixel Rain",   {0, 160, 255},   1005, 1012},
            {"Aurora Wave",  {0, 255, 140},   1005, 1006},
            {"Galaxy",       {255, 90, 255},  1006, 1012},
            {"Royal Crown",  {255, 180, 0},   1011, 1006},
            {"Lightning",    {255, 255, 80},  1011, 1012},
            {"Confetti",     {255, 70, 90},   1005, 1006},
            {"Hex Halo",     {80, 255, 255},  1012, 1005},
        };
        return s;
    }

    // ---------- GENERATOR DECO ----------
    static std::vector<Piece> build(int style, bool glow, bool orb) {
        std::vector<Piece> v;
        const auto& st = styles()[style];
        auto add = [&](float dx, float dy, float sx, float sy, float rot, int kind, bool alt) {
            if (kind == Orb && !orb) return;
            v.push_back({dx, dy, sx, sy, rot, kind, alt ? st.ch2 : st.ch1});
        };
        const float PI = 3.14159265f;

        switch (style) {
            case 0: { // Neon Ring
                for (int i = 0; i < 10; i++) {
                    float a = i * 36.f * PI / 180.f;
                    add(std::cos(a) * 34.f, std::sin(a) * 34.f, 0.22f, 0.22f, 0, Dot, i % 2);
                }
                for (int i = 0; i < 4; i++) {
                    float a = (i * 90.f + 45.f) * PI / 180.f;
                    add(std::cos(a) * 48.f, std::sin(a) * 48.f, 0.35f, 0.35f, 0, Orb, true);
                }
                break;
            }
            case 1: { // Neon Frame
                add(0, 26, 1.0f, 0.22f, 0, Bar, false);
                add(0, -26, 1.0f, 0.22f, 0, Bar, false);
                add(26, 0, 1.0f, 0.22f, 90, Bar, true);
                add(-26, 0, 1.0f, 0.22f, 90, Bar, true);
                add(26, 26, 0.2f, 0.2f, 45, Dot, true);
                add(-26, 26, 0.2f, 0.2f, 45, Dot, true);
                add(26, -26, 0.2f, 0.2f, 45, Dot, true);
                add(-26, -26, 0.2f, 0.2f, 45, Dot, true);
                add(0, 38, 0.3f, 0.3f, 0, Orb, true);
                add(0, -38, 0.3f, 0.3f, 0, Orb, true);
                break;
            }
            case 2: { // Cyber Grid
                for (int x = -2; x <= 2; x++) {
                    for (int y = -2; y <= 2; y++) {
                        if (std::max(std::abs(x), std::abs(y)) != 2) continue;
                        bool corner = std::abs(x) == 2 && std::abs(y) == 2;
                        add(x * 20.f, y * 20.f, corner ? 0.2f : 0.13f, corner ? 0.2f : 0.13f, 0,
                            corner ? Orb : Dot, (x + y) % 2 != 0);
                    }
                }
                break;
            }
            case 3: { // Starburst
                for (int i = 0; i < 8; i++) {
                    float a = i * 45.f * PI / 180.f;
                    add(std::cos(a) * 32.f, std::sin(a) * 32.f, 0.55f, 0.16f, i * 45.f, Bar, i % 2);
                }
                for (int i = 0; i < 4; i++) {
                    float a = (i * 90.f + 45.f) * PI / 180.f;
                    add(std::cos(a) * 50.f, std::sin(a) * 50.f, 0.25f, 0.25f, 0, Orb, false);
                }
                break;
            }
            case 4: { // Diamond Dust
                for (int sx = -1; sx <= 1; sx += 2) {
                    for (int sy = -1; sy <= 1; sy += 2) {
                        add(sx * 28.f, sy * 28.f, 0.3f, 0.3f, 45, Dot, sx * sy > 0);
                        add(sx * 42.f, sy * 14.f, 0.14f, 0.14f, 45, Dot, true);
                    }
                }
                add(42, 0, 0.3f, 0.3f, 0, Orb, false);
                add(-42, 0, 0.3f, 0.3f, 0, Orb, false);
                add(0, 42, 0.3f, 0.3f, 0, Orb, true);
                add(0, -42, 0.3f, 0.3f, 0, Orb, true);
                break;
            }
            case 5: { // Pixel Rain
                for (int i = -3; i <= 3; i++) {
                    for (int j = 0; j < 3; j++) {
                        float dy = 26.f + j * 12.f * (1 + (std::abs(i) & 1));
                        add(i * 14.f, dy, 0.12f + 0.04f * j, 0.12f + 0.04f * j, 0, Dot, (i + j) % 2);
                    }
                }
                add(0, 78, 0.35f, 0.35f, 0, Orb, true);
                add(-28, 70, 0.25f, 0.25f, 0, Orb, false);
                add(28, 70, 0.25f, 0.25f, 0, Orb, false);
                break;
            }
            case 6: { // Aurora Wave
                for (int i = -5; i <= 5; i++) {
                    float w = std::sin(i * 0.7f) * 10.f;
                    add(i * 10.f, 30.f + w, 0.16f, 0.16f, 0, Dot, i % 2);
                    add(i * 10.f, -30.f - w, 0.16f, 0.16f, 0, Dot, (i + 1) % 2);
                }
                add(0, 46, 0.3f, 0.3f, 0, Orb, true);
                add(0, -46, 0.3f, 0.3f, 0, Orb, true);
                break;
            }
            case 7: { // Galaxy
                for (int i = 0; i < 18; i++) {
                    float a = i * 0.55f;
                    float r = 14.f + i * 2.2f;
                    float s = 0.08f + 0.01f * i;
                    add(std::cos(a) * r, std::sin(a) * r, s, s, 0, Dot, i % 3 == 0);
                }
                add(0, 0, 0.3f, 0.3f, 45, Orb, true);
                break;
            }
            case 8: { // Royal Crown
                add(0, 24, 1.0f, 0.25f, 0, Bar, false);
                add(-18, 36, 0.2f, 0.2f, 45, Dot, true);
                add(0, 44, 0.26f, 0.26f, 45, Dot, true);
                add(18, 36, 0.2f, 0.2f, 45, Dot, true);
                add(-18, 50, 0.3f, 0.3f, 0, Orb, true);
                add(0, 58, 0.38f, 0.38f, 0, Orb, true);
                add(18, 50, 0.3f, 0.3f, 0, Orb, true);
                break;
            }
            case 9: { // Lightning
                for (int i = 0; i < 8; i++) {
                    float up = (i % 2) ? 1.f : -1.f;
                    add(-35.f + i * 10.f, 28.f + up * 8.f, 0.4f, 0.14f, up * 40.f, Bar, i % 2);
                }
                add(-40, 28, 0.28f, 0.28f, 0, Orb, true);
                add(40, 28, 0.28f, 0.28f, 0, Orb, true);
                break;
            }
            case 10: { // Confetti
                unsigned seed = 1337;
                auto rnd = [&]() {
                    seed = seed * 1664525u + 1013904223u;
                    return (seed >> 8) / 16777216.f;
                };
                for (int i = 0; i < 14; i++) {
                    float a = rnd() * 2.f * PI;
                    float r = 22.f + rnd() * 24.f;
                    float s = 0.1f + rnd() * 0.15f;
                    add(std::cos(a) * r, std::sin(a) * r, s, s * 0.6f, rnd() * 180.f,
                        (i % 5 == 0) ? Orb : Bar, i % 2);
                }
                break;
            }
            case 11: { // Hex Halo
                for (int i = 0; i < 6; i++) {
                    float a = (i * 60.f + 30.f) * PI / 180.f;
                    add(std::cos(a) * 38.f, std::sin(a) * 38.f, 0.26f, 0.26f, 45, Dot, i % 2);
                    add(std::cos(a) * 24.f, std::sin(a) * 24.f, 0.12f, 0.12f, 0, Dot, true);
                    add(std::cos(a) * 52.f, std::sin(a) * 52.f, 0.22f, 0.22f, 0, Orb, false);
                }
                break;
            }
        }

        // Glow: halo berlian di belakang block
        if (glow) {
            add(0, 0, 1.15f, 1.15f, 45, Halo, true);
            add(0, 0, 0.8f, 0.8f, 0, Halo, false);
        }
        return v;
    }

    // ---------- TERAPKAN DECO KE BLOCK TERPILIH ----------
    static void applyDeco(EditorUI* ui, int style, bool glow, bool orb) {
        auto sel = ui->getSelectedObjects();
        if (!sel || sel->count() == 0) {
            FLAlertLayer::create("Neon Deco", "Pilih block dulu di editor, baru tekan DECO!", "OK")->show();
            return;
        }
        auto layer = ui->m_editorLayer;
        auto pieces = build(style, glow, orb);
        int customOrb = static_cast<int>(Mod::get()->getSettingValue<int64_t>("orb-object-id"));

        std::set<std::tuple<int, int, int, int>> seen;
        int created = 0;
        const int LIMIT = 1500;

        for (auto* obj : CCArrayExt<GameObject*>(sel)) {
            auto base = obj->getPosition();
            for (auto const& p : pieces) {
                if (created >= LIMIT) break;
                float x = base.x + p.dx;
                float y = base.y + p.dy;
                auto key = std::make_tuple((int)std::round(x), (int)std::round(y), p.kind, (int)p.rot);
                if (!seen.insert(key).second) continue;

                int id = 1;
                float rot = p.rot;
                if (p.kind == Bar) id = 40;
                if (p.kind == Orb) {
                    if (customOrb > 0) id = customOrb;
                    else rot += 45.f; // berlian bawaan
                }

                auto o = layer->createObject(id, ccp(x, y), true);
                if (!o) continue;
                o->updateCustomScaleX(p.sx);
                o->updateCustomScaleY(p.sy);
                if (rot != 0.f) o->setRotation(rot);
                o->m_zLayer = (p.kind == Halo) ? ZLayer::B4 : ZLayer::B3;
                if (o->m_baseColor) o->m_baseColor->m_colorID = p.ch;
                created++;
            }
        }

        Notification::create(
            fmt::format("Deco {} dipakai! ({} objek)", styles()[style].name, created),
            NotificationIcon::Success
        )->show();
    }

    // ---------- KOMPONEN UI NEON ----------
    // Kotak neon dengan border bercahaya + teks
    static CCNode* neonBox(float w, float h, ccColor3B c, const char* text, float tscale, bool strong) {
        auto root = CCNode::create();
        root->setContentSize({w, h});
        root->setAnchorPoint({0.5f, 0.5f});

        auto halo = CCScale9Sprite::create("square02_001.png");
        halo->setContentSize({w + 10.f, h + 10.f});
        halo->setColor(c);
        halo->setOpacity(strong ? 190 : 70);
        halo->setPosition({w / 2, h / 2});
        root->addChild(halo);
        if (strong) {
            halo->runAction(CCRepeatForever::create(CCSequence::create(
                CCFadeTo::create(0.7f, 70), CCFadeTo::create(0.7f, 200), nullptr)));
        }

        auto border = CCScale9Sprite::create("square02_001.png");
        border->setContentSize({w + 2.f, h + 2.f});
        border->setColor(c);
        border->setPosition({w / 2, h / 2});
        root->addChild(border);

        auto inner = CCScale9Sprite::create("square02_001.png");
        inner->setContentSize({w - 2.f, h - 2.f});
        inner->setColor({12, 8, 30});
        inner->setOpacity(240);
        inner->setPosition({w / 2, h / 2});
        root->addChild(inner);

        auto label = CCLabelBMFont::create(text, "bigFont.fnt");
        label->setColor(c);
        label->limitLabelWidth(w - 12.f, tscale, 0.15f);
        label->setPosition({w / 2, h / 2 + 1.f});
        label->setTag(7);
        root->addChild(label);
        return root;
    }

    static void setBoxText(CCNode* box, std::string const& text, float w, float tscale) {
        if (!box) return;
        if (auto l = typeinfo_cast<CCLabelBMFont*>(box->getChildByTag(7))) {
            l->setString(text.c_str());
            l->limitLabelWidth(w - 12.f, tscale, 0.15f);
        }
    }

    // ---------- POPUP DECO ----------
    class NeonDecoLayer : public CCLayer {
    protected:
        EditorUI* m_ui = nullptr;
        int m_sel = 0;
        int m_page = 0;
        bool m_glow = true;
        bool m_orb = true;
        CCMenu* m_cardMenu = nullptr;
        CCLabelBMFont* m_info = nullptr;
        CCNode* m_glowBox = nullptr;
        CCNode* m_orbBox = nullptr;

        static constexpr int PER_PAGE = 6;

        int pageCount() const {
            return (int)((styles().size() + PER_PAGE - 1) / PER_PAGE);
        }

        bool init(EditorUI* ui) {
            if (!CCLayer::init()) return false;
            m_ui = ui;

            auto win = CCDirector::sharedDirector()->getWinSize();
            this->setTouchEnabled(true);
            this->setTouchMode(kCCTouchesOneByOne);
            this->setTouchPriority(-500);
            this->setKeypadEnabled(true);

            // latar gelap
            this->addChild(CCLayerColor::create({0, 0, 0, 175}));

            // garis neon atas & bawah layar
            auto top = CCLayerColor::create({0, 255, 240, 255}, win.width, 2.f);
            top->setPosition({0, win.height - 2.f});
            top->runAction(CCRepeatForever::create(CCSequence::create(
                CCFadeTo::create(0.9f, 60), CCFadeTo::create(0.9f, 255), nullptr)));
            this->addChild(top);
            auto bot = CCLayerColor::create({255, 0, 200, 255}, win.width, 2.f);
            bot->runAction(CCRepeatForever::create(CCSequence::create(
                CCFadeTo::create(0.9f, 255), CCFadeTo::create(0.9f, 60), nullptr)));
            this->addChild(bot);

            auto center = CCNode::create();
            center->setPosition(win / 2);
            this->addChild(center);

            // panel utama
            auto panel = neonBox(400.f, 262.f, {0, 255, 240}, "", 0.5f, true);
            panel->setPosition({-200.f, -131.f});
            panel->setAnchorPoint({0, 0});
            center->addChild(panel, -1);

            // judul pelangi neon
            auto title = CCLabelBMFont::create("NEON DECO", "goldFont.fnt");
            title->setScale(0.9f);
            title->setPosition({0, 108});
            title->runAction(CCRepeatForever::create(CCSequence::create(
                CCTintTo::create(0.9f, 255, 0, 200),
                CCTintTo::create(0.9f, 0, 255, 240),
                CCTintTo::create(0.9f, 140, 255, 0),
                CCTintTo::create(0.9f, 255, 230, 0),
                nullptr)));
            center->addChild(title);

            auto line = CCLayerColor::create({255, 0, 200, 255}, 150.f, 2.f);
            line->setPosition({-75.f, 92.f});
            line->runAction(CCRepeatForever::create(CCSequence::create(
                CCFadeTo::create(0.8f, 70), CCFadeTo::create(0.8f, 255), nullptr)));
            center->addChild(line);

            // menu kartu style
            m_cardMenu = CCMenu::create();
            m_cardMenu->setPosition({0, 0});
            m_cardMenu->setTouchPriority(-510);
            center->addChild(m_cardMenu);

            // info halaman / nama style
            m_info = CCLabelBMFont::create("", "chatFont.fnt");
            m_info->setScale(0.75f);
            m_info->setPosition({0, -50});
            center->addChild(m_info);

            // menu tombol
            auto menu = CCMenu::create();
            menu->setPosition({0, 0});
            menu->setTouchPriority(-510);
            center->addChild(menu);

            // tutup
            auto closeBtn = CCMenuItemSpriteExtra::create(
                neonBox(30, 30, {255, 60, 80}, "X", 0.6f, true),
                nullptr, this, menu_selector(NeonDecoLayer::onClose));
            closeBtn->setPosition({196, 124});
            menu->addChild(closeBtn);

            // panah halaman
            auto prev = CCMenuItemSpriteExtra::create(
                neonBox(26, 50, {255, 0, 200}, "<", 0.7f, false),
                nullptr, this, menu_selector(NeonDecoLayer::onPrev));
            prev->setPosition({-182, 22});
            menu->addChild(prev);
            auto next = CCMenuItemSpriteExtra::create(
                neonBox(26, 50, {255, 0, 200}, ">", 0.7f, false),
                nullptr, this, menu_selector(NeonDecoLayer::onNext));
            next->setPosition({182, 22});
            menu->addChild(next);

            // baris tombol bawah: Glow, Orb, Acak, Pilih
            float widths[4] = {84.f, 84.f, 72.f, 100.f};
            float gap = 8.f;
            float total = widths[0] + widths[1] + widths[2] + widths[3] + gap * 3;
            float x = -total / 2.f;
            float y = -92.f;

            auto place = [&](int i, CCMenuItemSpriteExtra* item) {
                item->setPosition({x + widths[i] / 2.f, y});
                menu->addChild(item);
                x += widths[i] + gap;
            };

            m_glowBox = neonBox(widths[0], 34, {255, 230, 0}, "Glow: ON", 0.5f, false);
            place(0, CCMenuItemSpriteExtra::create(m_glowBox, nullptr, this, menu_selector(NeonDecoLayer::onGlow)));

            m_orbBox = neonBox(widths[1], 34, {0, 160, 255}, "Orb: ON", 0.5f, false);
            place(1, CCMenuItemSpriteExtra::create(m_orbBox, nullptr, this, menu_selector(NeonDecoLayer::onOrb)));

            place(2, CCMenuItemSpriteExtra::create(
                neonBox(widths[2], 34, {255, 0, 200}, "Acak", 0.5f, false),
                nullptr, this, menu_selector(NeonDecoLayer::onRandom)));

            place(3, CCMenuItemSpriteExtra::create(
                neonBox(widths[3], 34, {80, 255, 80}, "PILIH", 0.55f, true),
                nullptr, this, menu_selector(NeonDecoLayer::onApply)));

            this->refresh();
            return true;
        }

        void refresh() {
            m_cardMenu->removeAllChildrenWithCleanup(true);
            auto const& st = styles();
            int start = m_page * PER_PAGE;
            for (int i = 0; i < PER_PAGE; i++) {
                int idx = start + i;
                if (idx >= (int)st.size()) break;
                int col = i % 3;
                int row = i / 3;
                auto node = neonBox(104.f, 54.f, st[idx].color, st[idx].name, 0.45f, idx == m_sel);
                auto item = CCMenuItemSpriteExtra::create(node, nullptr, this, menu_selector(NeonDecoLayer::onCard));
                item->setTag(idx);
                item->setPosition({(col - 1) * 112.f, 52.f - row * 64.f});
                m_cardMenu->addChild(item);
            }
            m_info->setString(fmt::format("{}  |  Halaman {}/{}", st[m_sel].name, m_page + 1, pageCount()).c_str());
            setBoxText(m_glowBox, m_glow ? "Glow: ON" : "Glow: OFF", 84.f, 0.5f);
            setBoxText(m_orbBox, m_orb ? "Orb: ON" : "Orb: OFF", 84.f, 0.5f);
        }

        void onCard(CCObject* s) {
            m_sel = static_cast<CCNode*>(s)->getTag();
            this->refresh();
        }
        void onPrev(CCObject*) {
            m_page = (m_page + pageCount() - 1) % pageCount();
            this->refresh();
        }
        void onNext(CCObject*) {
            m_page = (m_page + 1) % pageCount();
            this->refresh();
        }
        void onGlow(CCObject*) {
            m_glow = !m_glow;
            this->refresh();
        }
        void onOrb(CCObject*) {
            m_orb = !m_orb;
            this->refresh();
        }
        void onRandom(CCObject*) {
            static std::mt19937 rng{std::random_device{}()};
            m_sel = (int)(rng() % styles().size());
            m_page = m_sel / PER_PAGE;
            m_glow = rng() % 2;
            m_orb = rng() % 2;
            this->refresh();
        }
        void onApply(CCObject*) {
            applyDeco(m_ui, m_sel, m_glow, m_orb);
            this->close();
        }
        void onClose(CCObject*) {
            this->close();
        }
        void close() {
            this->setKeypadEnabled(false);
            this->setTouchEnabled(false);
            this->removeFromParentAndCleanup(true);
        }

        bool ccTouchBegan(CCTouch*, CCEvent*) override { return true; } // blokir sentuhan ke editor
        void keyBackClicked() override { this->close(); }

    public:
        static NeonDecoLayer* create(EditorUI* ui) {
            auto ret = new NeonDecoLayer();
            if (ret && ret->init(ui)) {
                ret->autorelease();
                return ret;
            }
            CC_SAFE_DELETE(ret);
            return nullptr;
        }
    };

} // namespace neon

// ---------- HOOK EDITOR: tambah tombol DECO ----------
class $modify(NeonEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto win = CCDirector::sharedDirector()->getWinSize();

        auto menu = CCMenu::create();
        menu->setID("neon-deco-menu"_spr);
        menu->setPosition({0, 0});

        auto btn = CCMenuItemSpriteExtra::create(
            neon::neonBox(64.f, 32.f, {0, 255, 240}, "DECO", 0.5f, true),
            nullptr, this, menu_selector(NeonEditorUI::onNeonDeco));
        btn->setPosition({46.f, win.height * 0.58f});
        menu->addChild(btn);

        this->addChild(menu, 100);
        return true;
    }

    void onNeonDeco(CCObject*) {
        auto layer = neon::NeonDecoLayer::create(this);
        if (!layer) return;
        CCDirector::sharedDirector()->getRunningScene()->addChild(layer, 9999);
    }
};
