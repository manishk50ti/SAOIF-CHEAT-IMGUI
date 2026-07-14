#include "features.h"
#include "game.h"
#include "il2cp.h"
#include "../imgui/imgui.h"
#include <cstdio>
#include <algorithm>

uintptr_t IL2List::ItemsArr() const {
    if (!ptr) return 0;
    return IL2CPP::Read<uintptr_t>(ptr + 0x10);
}
int32_t IL2List::Count() const {
    if (!ptr) return 0;
    return IL2CPP::Read<int32_t>(ptr + 0x18);
}
uintptr_t IL2List::Get(int i) const {
    uintptr_t arr = ItemsArr();
    if (!arr) return 0;
    return IL2CPP::Read<uintptr_t>(arr + 0x20 + (uintptr_t)i * 8);
}

Features& Features::Get() {
    static Features inst;
    return inst;
}

void Features::RefreshAddresses() {
    m_playerBase      = Game::GetControlPlayer();
    m_playerParam     = m_playerBase ? Game::GetPlayerParameterDirect(m_playerBase) : 0;
    m_buffController  = m_playerBase
        ? IL2CPP::Read<uintptr_t>(m_playerBase + Game::Offset::CharacterBase::m_BuffController)
        : 0;
}

uintptr_t Features::GetBuffController() {
    if (!m_playerBase) return 0;
    return IL2CPP::Read<uintptr_t>(m_playerBase + Game::Offset::CharacterBase::m_BuffController);
}

void Features::ApplyAll() {
    RefreshAddresses();
    if (!m_playerBase || !m_playerParam) return;

    int64_t maxhp = Game::ReadMaxHp_Direct(m_playerParam);
    if (maxhp <= 0 || maxhp > 999'999'999LL) return;

    if (m_bGodMode)         ApplyGodMode();
    if (m_bInfSP)           ApplyInfSP();
    if (m_bInfMaxHP)        ApplyInfMaxHP();
    if (m_bSuperRecoverySP) ApplySuperRecoverySP();
    if (m_bAlwaysMaxHpRate) ApplyAlwaysMaxHpRate();
    if (m_bCustomWalk)      ApplyCustomWalk();
    if (m_bCustomRun)       ApplyCustomRun();
    if (m_bCustomDash)      ApplyCustomDash();
    if (m_bCustomStepSpeed) ApplyCustomStepSpeed();
    if (m_bNoCooldown)      ApplyNoCooldown();
    if (m_bOneHitKill)      ApplyOneHitKill();
    if (m_bDamageMultiplier) ApplyDamageMultiplier();
    if (m_bRemoveDebuff)    ApplyRemoveDebuff();
    if (m_bNoClip)          ApplyNoClip();
    if (m_bSuperGravity)    ApplySuperGravity();
    if (m_bIgnoreMove)      ApplyIgnoreMove();
    if (m_bAlwaysGrounded)  ApplyAlwaysGrounded();
    if (m_bInfiniteBuffTime)  ApplyInfiniteBuffTime();
    if (m_bAutoRemoveDebuff)  ApplyAutoRemoveDebuff();
    if (m_bShowBuffList)      PollBuffList();

    if (m_bRequestRemoveAll) {
        CallRemoveAllBuff();
        m_bRequestRemoveAll = false;
    }
    if (m_pendingRemoveBuffID >= 0) {
        CallRemoveBuff(m_pendingRemoveBuffID);
        m_pendingRemoveBuffID = -1;
    }
}

void Features::ApplyGodMode() {
    if (!m_playerParam) return;
    Game::WriteHp_Direct(m_playerParam, Game::ReadMaxHp_Direct(m_playerParam));
    Game::WriteHpRate_Direct(m_playerParam, 100);
}

void Features::ApplyInfSP() {
    if (!m_playerParam) return;
    Game::WriteSp_Direct(m_playerParam, (float)Game::ReadMaxSp_Direct(m_playerParam));
}

void Features::ApplyInfMaxHP() {
    if (!m_playerParam) return;
    IL2CPP::Write<int64_t>(m_playerParam + Game::Offset::PlayerParameter::MaxHp, 999999LL);
    IL2CPP::Write<int64_t>(m_playerParam + Game::Offset::PlayerParameter::Hp, 999999LL);
}

void Features::ApplySuperRecoverySP() {
    if (!m_playerParam) return;
    Game::WriteRecoverySP_Direct(m_playerParam, 999.0f);
    Game::WriteRecoverySPTime_Direct(m_playerParam, 0.01f);
    Game::WriteRecoverySPWaitTime_Direct(m_playerParam, 0.01f);
}

void Features::ApplyAlwaysMaxHpRate() {
    if (!m_playerParam) return;
    Game::WriteHpRate_Direct(m_playerParam, 100);
}

void Features::ApplyCustomWalk() {
    if (!m_playerBase) return;
    IL2CPP::Write<float>(m_playerBase + Game::Offset::CharacterBase::m_walkSpeed, m_fWalkSpeed);
}

void Features::ApplyCustomRun() {
    if (!m_playerBase) return;
    IL2CPP::Write<float>(m_playerBase + Game::Offset::CharacterBase::m_runSpeed, m_fRunSpeed);
}

void Features::ApplyCustomDash() {
    if (!m_playerBase) return;
    IL2CPP::Write<float>(m_playerBase + Game::Offset::CharacterBase::m_dashSpeed, m_fDashSpeed);
}

void Features::ApplyCustomStepSpeed() {
    if (!m_playerBase) return;
    IL2CPP::Write<float>(m_playerBase + Game::Offset::CharacterBase::m_stepSpeed, m_fStepSpeed);
}

void Features::ApplyNoCooldown() {
    if (!m_playerBase) return;
    IL2CPP::Write<float>(m_playerBase + Game::Offset::CharacterBase::m_skillTime, 0.0f);
    IL2CPP::Write<int32_t>(m_playerBase + Game::Offset::CharacterBase::m_updateStatus, 0);

    uintptr_t accelData = IL2CPP::Read<uintptr_t>(m_playerBase + Game::Offset::CharacterBase::m_AccelSkillStatus);
    if (accelData) {
        uintptr_t currentData = IL2CPP::Read<uintptr_t>(accelData + 0x10);
        if (currentData) IL2CPP::Write<float>(currentData + 0x10, 0.0f);
    }
    uintptr_t fullBurstData = IL2CPP::Read<uintptr_t>(m_playerBase + Game::Offset::CharacterBase::m_FullBurstStatus);
    if (fullBurstData) {
        uintptr_t currentStatus = IL2CPP::Read<uintptr_t>(fullBurstData + 0x10);
        if (currentStatus) IL2CPP::Write<float>(currentStatus + 0x24, 0.0f);
    }
    uintptr_t superSwitchData = IL2CPP::Read<uintptr_t>(m_playerBase + Game::Offset::CharacterBase::m_SuperSwitchStatus);
    if (superSwitchData) {
        uintptr_t currentData = IL2CPP::Read<uintptr_t>(superSwitchData + 0x10);
        if (currentData) IL2CPP::Write<float>(currentData + 0x10, 0.0f);
    }
}

void Features::ApplyRemoveDebuff() {
    if (!m_playerBase) return;
    IL2CPP::Write<float>(m_playerBase + Game::Offset::CharacterBase::m_DebuffSpeed, 0.0f);
    IL2CPP::Write<float>(m_playerBase + Game::Offset::CharacterBase::m_DebuffMotion, 0.0f);
}

void Features::ApplyNoClip() {
    if (!m_playerBase) return;
    IL2CPP::Write<bool>(m_playerBase + Game::Offset::CharacterBase::IsThroughWall, true);
}

void Features::ApplySuperGravity() {
    if (!m_playerBase) return;
    IL2CPP::Write<float>(m_playerBase + Game::Offset::CharacterBase::m_gVelocity, m_fGravityVel);
    IL2CPP::Write<float>(m_playerBase + Game::Offset::CharacterBase::m_gAcc, m_fGravityAcc);
}

void Features::ApplyIgnoreMove() {
    if (!m_playerBase) return;
    IL2CPP::Write<bool>(m_playerBase + Game::Offset::CharacterBase::m_autoMove, false);
    IL2CPP::Write<bool>(m_playerBase + Game::Offset::CharacterBase::m_StaticObject, true);
}

void Features::ApplyAlwaysGrounded() {
    if (!m_playerBase) return;
    IL2CPP::Write<bool>(m_playerBase + Game::Offset::CharacterBase::isGrounded, true);
    IL2CPP::Write<bool>(m_playerBase + Game::Offset::CharacterBase::IsFall, false);
}

void Features::ApplyOneHitKill() {
    uintptr_t cm = Game::GetCharacterManager();
    if (!cm) return;
    IL2List mobList{ IL2CPP::Read<uintptr_t>(cm + Game::Offset::CharacterManager::m_MobList) };
    int32_t cnt = mobList.Count();
    if (cnt <= 0 || cnt > 512) return;
    for (int i = 0; i < cnt; ++i) {
        uintptr_t mob = mobList.Get(i);
        if (!mob) continue;
        uintptr_t param = IL2CPP::Read<uintptr_t>(mob + Game::Offset::Mob::m_Parameter);
        if (!param) continue;
        IL2CPP::Write<int64_t>(param + Game::Offset::MobParameter::Hp, 1LL);
    }
}

void Features::ApplyDamageMultiplier() {
    uintptr_t cm = Game::GetCharacterManager();
    if (!cm) return;
    IL2List mobList{ IL2CPP::Read<uintptr_t>(cm + Game::Offset::CharacterManager::m_MobList) };
    int32_t cnt = mobList.Count();
    if (cnt <= 0 || cnt > 512) return;
    for (int i = 0; i < cnt; ++i) {
        uintptr_t mob = mobList.Get(i);
        if (!mob) continue;
        uintptr_t param = IL2CPP::Read<uintptr_t>(mob + Game::Offset::Mob::m_Parameter);
        if (!param) continue;
        int64_t hp = IL2CPP::Read<int64_t>(param + Game::Offset::MobParameter::Hp);
        if (hp <= 0) continue;
        float ratio = 1.0f / m_fDamageMult;
        int64_t newHp = (int64_t)((float)hp * ratio);
        if (newHp < 1) newHp = 1;
        IL2CPP::Write<int64_t>(param + Game::Offset::MobParameter::Hp, newHp);
    }
}

void Features::CallRemoveAllBuff() {
    uintptr_t bc = GetBuffController();
    if (!bc) return;
    using Fn = void(*)(uintptr_t, void*);
    auto fn = IL2CPP::GetMethod<Fn>(BuffRVA::RemoveAllBuff);
    if (fn) fn(bc, nullptr);
}

void Features::CallRemoveBuff(int buffID) {
    uintptr_t bc = GetBuffController();
    if (!bc) return;
    using Fn = void(*)(uintptr_t, int, void*);
    auto fn = IL2CPP::GetMethod<Fn>(BuffRVA::RemoveBuff_ID);
    if (fn) fn(bc, buffID, nullptr);
}

void Features::ApplyInfiniteBuffTime() {
    uintptr_t bc = GetBuffController();
    if (!bc) return;
    IL2List list{ IL2CPP::Read<uintptr_t>(bc + BuffCtrlOffset::m_BuffList) };
    int32_t cnt = list.Count();
    if (cnt <= 0 || cnt > 64) return;
    for (int i = 0; i < cnt; ++i) {
        uintptr_t buff = list.Get(i);
        if (!buff) continue;
        IL2CPP::Write<bool>(buff + BuffOffset::IsTimeInfinity, true);
        IL2CPP::Write<float>(buff + BuffOffset::RemainTime, 9999.0f);
    }
}

void Features::ApplyAutoRemoveDebuff() {
    uintptr_t bc = GetBuffController();
    if (!bc) return;
    IL2List list{ IL2CPP::Read<uintptr_t>(bc + BuffCtrlOffset::m_BuffList) };
    int32_t cnt = list.Count();
    if (cnt <= 0 || cnt > 64) return;
    std::vector<int> debuffIDs;
    for (int i = 0; i < cnt; ++i) {
        uintptr_t buff = list.Get(i);
        if (!buff) continue;
        int32_t btype = IL2CPP::Read<int32_t>(buff + BuffOffset::BuffType);
        if (btype == 2) {
            debuffIDs.push_back(IL2CPP::Read<int32_t>(buff + BuffOffset::BuffID));
        }
    }
    using Fn = void(*)(uintptr_t, int, void*);
    auto fn = IL2CPP::GetMethod<Fn>(BuffRVA::RemoveBuff_ID);
    if (!fn) return;
    for (int id : debuffIDs) {
        fn(bc, id, nullptr);
    }
}

void Features::PollBuffList() {
    m_buffSnapshots.clear();
    uintptr_t bc = GetBuffController();
    if (!bc) return;
    IL2List list{ IL2CPP::Read<uintptr_t>(bc + BuffCtrlOffset::m_BuffList) };
    int32_t cnt = list.Count();
    if (cnt <= 0 || cnt > 64) return;
    for (int i = 0; i < cnt; ++i) {
        uintptr_t buff = list.Get(i);
        if (!buff) continue;
        BuffSnapshot s{};
        s.buffID     = IL2CPP::Read<int32_t>(buff + BuffOffset::BuffID);
        s.buffType   = IL2CPP::Read<int32_t>(buff + BuffOffset::BuffType);
        s.category   = IL2CPP::Read<int16_t>(buff + BuffOffset::Category);
        s.remainTime = IL2CPP::Read<float>(buff + BuffOffset::RemainTime);
        s.isInfinite = IL2CPP::Read<bool>(buff + BuffOffset::IsTimeInfinity);
        s.isDebuff   = (s.buffType == 2);
        m_buffSnapshots.push_back(s);
    }
}

static void StyleSAO() {
    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.03f, 0.03f, 0.06f, 0.95f));
    ImGui::PushStyleColor(ImGuiCol_TitleBg, ImVec4(0.06f, 0.06f, 0.20f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_TitleBgActive, ImVec4(0.10f, 0.10f, 0.40f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.15f, 0.15f, 0.45f, 0.70f));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0.22f, 0.22f, 0.65f, 0.80f));
    ImGui::PushStyleColor(ImGuiCol_CheckMark, ImVec4(0.35f, 0.75f, 1.00f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_SliderGrab, ImVec4(0.35f, 0.75f, 1.00f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_SliderGrabActive, ImVec4(0.50f, 0.85f, 1.00f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.15f, 0.15f, 0.40f, 0.85f));
    ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.25f, 0.25f, 0.65f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.35f, 0.35f, 0.80f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.08f, 0.08f, 0.15f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0.14f, 0.14f, 0.28f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0.18f, 0.18f, 0.35f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_Tab, ImVec4(0.08f, 0.08f, 0.25f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_TabHovered, ImVec4(0.20f, 0.20f, 0.50f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_TabActive, ImVec4(0.16f, 0.16f, 0.45f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_Separator, ImVec4(0.22f, 0.22f, 0.50f, 0.80f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, ImVec4(0.05f, 0.05f, 0.10f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrab, ImVec4(0.20f, 0.20f, 0.45f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabHovered, ImVec4(0.30f, 0.30f, 0.65f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_ScrollbarGrabActive, ImVec4(0.40f, 0.40f, 0.80f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.88f, 0.88f, 0.95f, 1.00f));
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, ImVec4(0.50f, 0.50f, 0.65f, 1.00f));
}
static constexpr int STYLE_COLOR_COUNT = 24;

void Features::RenderMenu() {
    if (!m_bMenuOpen) return;

    StyleSAO();

    ImGui::SetNextWindowSize(ImVec2(480, 620), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(20, 20), ImGuiCond_FirstUseEver);

    ImGui::Begin("SAOIF Cheat v2.0", &m_bMenuOpen,
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

    bool inGame = (m_playerBase != 0);
    ImGui::TextColored(inGame ? ImVec4(0.2f, 1.0f, 0.3f, 1) : ImVec4(1, 0.3f, 0.3f, 1),
        "Status: %s", inGame ? "IN GAME" : "NO PLAYER");
    ImGui::SameLine(ImGui::GetWindowWidth() - 90);
    ImGui::TextDisabled("SLA:CHTS v2");
    ImGui::Separator();

    if (m_bShowPlayerInfo && m_playerParam) {
        int64_t hp  = Game::ReadHp_Direct(m_playerParam);
        int64_t mhp = Game::ReadMaxHp_Direct(m_playerParam);
        float sp = Game::ReadSp_Direct(m_playerParam);
        int32_t msp = Game::ReadMaxSp_Direct(m_playerParam);
        int32_t lvl = Game::ReadLevel_Direct(m_playerParam);
        int32_t hpRate = Game::ReadHpRate_Direct(m_playerParam);
        float recSP = Game::ReadRecoverySP_Direct(m_playerParam);

        ImGui::TextColored(ImVec4(0.9f, 0.85f, 0.3f, 1), "Lv%d", lvl);
        ImGui::SameLine();
        ImGui::ProgressBar((float)hp / (float)mhp, ImVec2(120, 0), "");
        ImGui::SameLine();
        ImGui::Text("HP %lld/%lld", hp, mhp);
        ImGui::SameLine();
        ImGui::Text("SP %.0f/%d", sp, msp);
        ImGui::SameLine();
        ImGui::Text("Rate %d%%", hpRate);
        ImGui::Separator();
    }

    if (ImGui::BeginTabBar("MainTabs", ImGuiTabBarFlags_Reorderable | ImGuiTabBarFlags_FittingPolicyScroll)) {

        if (ImGui::BeginTabItem("Player")) {
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1), "Health & SP");
            ImGui::Separator();
            ImGui::Checkbox("God Mode", &m_bGodMode);
            
            ImGui::Checkbox("Infinite SP", &m_bInfSP);
            
            ImGui::Checkbox("Infinite Max HP", &m_bInfMaxHP);
            
            ImGui::Checkbox("Super Recovery SP", &m_bSuperRecoverySP);
           
            ImGui::Checkbox("Always Max HpRate", &m_bAlwaysMaxHpRate);
            
            ImGui::Checkbox("Remove Debuffs", &m_bRemoveDebuff);
            
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1), "Display");
            ImGui::Separator();
            ImGui::Checkbox("Show Stats Bar", &m_bShowPlayerInfo);
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Movement")) {
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1), "Custom Speeds");
            ImGui::Separator();
            ImGui::Checkbox("Walk Speed", &m_bCustomWalk);
            if (m_bCustomWalk) { ImGui::SameLine(150); ImGui::SetNextItemWidth(120); ImGui::SliderFloat("##wk", &m_fWalkSpeed, 0.5f, 50.f, "%.1f"); }
            ImGui::Checkbox("Run Speed", &m_bCustomRun);
            if (m_bCustomRun) { ImGui::SameLine(150); ImGui::SetNextItemWidth(120); ImGui::SliderFloat("##rn", &m_fRunSpeed, 0.5f, 80.f, "%.1f"); }
            ImGui::Checkbox("Dash Speed", &m_bCustomDash);
            if (m_bCustomDash) { ImGui::SameLine(150); ImGui::SetNextItemWidth(120); ImGui::SliderFloat("##ds", &m_fDashSpeed, 0.5f, 100.f, "%.1f"); }
            ImGui::Checkbox("Step Speed", &m_bCustomStepSpeed);
            if (m_bCustomStepSpeed) { ImGui::SameLine(150); ImGui::SetNextItemWidth(120); ImGui::SliderFloat("##ss", &m_fStepSpeed, 0.5f, 30.f, "%.1f"); }
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1), "Gravity");
            ImGui::Separator();
            ImGui::Checkbox("Super Gravity", &m_bSuperGravity);
            if (m_bSuperGravity) {
                ImGui::SameLine(150); ImGui::SetNextItemWidth(100);
                ImGui::SliderFloat("##gv", &m_fGravityVel, -30.0f, 0.0f, "%.1f");
                ImGui::SameLine(); ImGui::TextDisabled("Vel");
            }
            ImGui::Checkbox("Always Grounded", &m_bAlwaysGrounded);
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1), "Other");
            ImGui::Separator();
            ImGui::Checkbox("No Clip", &m_bNoClip);
           
            ImGui::Checkbox("Ignore Move Input", &m_bIgnoreMove);
          
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Combat")) {
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1), "Skills");
            ImGui::Separator();
            ImGui::Checkbox("No Cooldown", &m_bNoCooldown);
           
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1), "Damage");
            ImGui::Separator();
            ImGui::Checkbox("One Hit Kill", &m_bOneHitKill);
         
            if (m_bOneHitKill)
                ImGui::TextColored(ImVec4(1, 0.6f, 0.1f, 1), "  Active - writing mob HP");
            ImGui::Checkbox("Damage Multiplier", &m_bDamageMultiplier);
            if (m_bDamageMultiplier) {
                ImGui::SameLine(180); ImGui::SetNextItemWidth(120);
                ImGui::SliderFloat("##dm", &m_fDamageMult, 1.0f, 100.0f, "x%.1f");
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Buffs")) {
            ImGui::Spacing();
            bool bcValid = (GetBuffController() != 0);
            if (!bcValid) {
                ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1), "BuffController not found");
            }
            ImGui::BeginDisabled(!bcValid);
            ImGui::Checkbox("Infinite Buff Time", &m_bInfiniteBuffTime);
        
            ImGui::Checkbox("Auto Remove Debuffs", &m_bAutoRemoveDebuff);
         
            ImGui::Spacing(); ImGui::Separator(); ImGui::Spacing();
            if (ImGui::Button("Remove ALL Buffs", ImVec2(160, 0))) {
                m_bRequestRemoveAll = true;
            }
            ImGui::SameLine(); ImGui::TextDisabled("(buffs + debuffs)");
            ImGui::Spacing(); ImGui::Separator();
            ImGui::Text("Remove single buff by ID:");
            ImGui::Spacing();
            static int s_removeID = 0;
            ImGui::SetNextItemWidth(100);
            ImGui::InputInt("##bid", &s_removeID, 1, 10);
            ImGui::SameLine();
            if (ImGui::Button("Remove##single")) {
                m_pendingRemoveBuffID = s_removeID;
            }
            ImGui::Spacing(); ImGui::Separator();
            ImGui::EndDisabled();
            ImGui::Checkbox("Show Live Buff List", &m_bShowBuffList);
            if (m_bShowBuffList && bcValid) {
                ImGui::Spacing();
                ImGui::Text("Active buffs: %d", (int)m_buffSnapshots.size());
                ImGui::Spacing();
                if (ImGui::BeginTable("buffTbl", 5,
                    ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                    ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingFixedFit,
                    ImVec2(0, 180))) {
                    ImGui::TableSetupScrollFreeze(0, 1);
                    ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 50);
                    ImGui::TableSetupColumn("Type", ImGuiTableColumnFlags_WidthFixed, 55);
                    ImGui::TableSetupColumn("Cat", ImGuiTableColumnFlags_WidthFixed, 40);
                    ImGui::TableSetupColumn("Time", ImGuiTableColumnFlags_WidthFixed, 60);
                    ImGui::TableSetupColumn("Inf", ImGuiTableColumnFlags_WidthFixed, 30);
                    ImGui::TableHeadersRow();
                    for (auto& b : m_buffSnapshots) {
                        ImGui::TableNextRow();
                        if (b.isDebuff)
                            ImGui::TableSetBgColor(ImGuiTableBgTarget_RowBg0,
                                ImGui::ColorConvertFloat4ToU32(ImVec4(0.35f, 0.08f, 0.08f, 0.6f)));
                        ImGui::TableNextColumn(); ImGui::Text("%d", b.buffID);
                        ImGui::TableNextColumn();
                        if (b.isDebuff) ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1), "Debuff");
                        else ImGui::TextColored(ImVec4(0.4f, 0.8f, 1, 1), "Buff");
                        ImGui::TableNextColumn(); ImGui::Text("%d", (int)b.category);
                        ImGui::TableNextColumn();
                        if (b.isInfinite) ImGui::TextDisabled("INF");
                        else ImGui::Text("%.1fs", b.remainTime);
                        ImGui::TableNextColumn(); ImGui::Text("%s", b.isInfinite ? "Y" : "");
                    }
                    ImGui::EndTable();
                }
                if (!m_buffSnapshots.empty()) {
                    ImGui::Spacing();
                    ImGui::TextDisabled("Click [X] to remove a buff:");
                    for (auto& b : m_buffSnapshots) {
                        char lbl[32];
                        snprintf(lbl, sizeof(lbl), "X##%d", b.buffID);
                        if (ImGui::SmallButton(lbl)) m_pendingRemoveBuffID = b.buffID;
                        ImGui::SameLine();
                        if (b.isDebuff)
                            ImGui::TextColored(ImVec4(1, 0.4f, 0.4f, 1), "ID %d", b.buffID);
                        else
                            ImGui::TextColored(ImVec4(0.5f, 0.9f, 1, 1), "ID %d", b.buffID);
                    }
                }
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Visuals")) {
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1), "Display");
            ImGui::Separator();
            ImGui::Checkbox("Show FPS Counter", &m_bShowFPS);
            ImGui::Spacing();
            ImGui::TextColored(ImVec4(0.4f, 0.8f, 1.0f, 1), "Menu Settings");
            ImGui::Separator();
            ImGui::Text("Window Opacity");
            ImGui::SameLine();
            float opacity = ImGui::GetStyle().Alpha;
            if (ImGui::SliderFloat("##opacity", &opacity, 0.5f, 1.0f, "%.2f")) {
                ImGui::GetStyle().Alpha = opacity;
            }
            ImGui::EndTabItem();
        }

        if (ImGui::BeginTabItem("Debug")) {
            ImGui::Spacing();
            ImGui::Text("playerBase     0x%llX", (unsigned long long)m_playerBase);
            ImGui::Text("playerParam    0x%llX", (unsigned long long)m_playerParam);
            ImGui::Text("buffController 0x%llX", (unsigned long long)m_buffController);
            if (m_playerParam) {
                ImGui::Separator(); ImGui::Spacing();
                ImGui::Text("HP     [0x%02X] = %lld", Game::Offset::PlayerParameter::Hp, Game::ReadHp_Direct(m_playerParam));
                ImGui::Text("MaxHP  [0x%02X] = %lld", Game::Offset::PlayerParameter::MaxHp, Game::ReadMaxHp_Direct(m_playerParam));
                ImGui::Text("SP     [0x%02X] = %.2f", Game::Offset::PlayerParameter::Sp, Game::ReadSp_Direct(m_playerParam));
                ImGui::Text("MaxSP  [0x%02X] = %d", Game::Offset::PlayerParameter::MaxSp, Game::ReadMaxSp_Direct(m_playerParam));
                ImGui::Text("Level  [0x%02X] = %d", Game::Offset::PlayerParameter::Level, Game::ReadLevel_Direct(m_playerParam));
                ImGui::Text("RecovSP[0x%02X] = %.2f", Game::Offset::PlayerParameter::RecoverySP, Game::ReadRecoverySP_Direct(m_playerParam));
                ImGui::Text("RecSPTm[0x%02X] = %.2f", Game::Offset::PlayerParameter::RecoverySPTime, Game::ReadRecoverySPTime_Direct(m_playerParam));
                ImGui::Text("HpRate [0x%02X] = %d", Game::Offset::PlayerParameter::HpRate, Game::ReadHpRate_Direct(m_playerParam));
            }
            if (m_playerBase) {
                ImGui::Separator(); ImGui::Spacing();
                float walk = IL2CPP::Read<float>(m_playerBase + Game::Offset::CharacterBase::m_walkSpeed);
                float run = IL2CPP::Read<float>(m_playerBase + Game::Offset::CharacterBase::m_runSpeed);
                float move = IL2CPP::Read<float>(m_playerBase + Game::Offset::CharacterBase::m_moveSpeed);
                float jump = IL2CPP::Read<float>(m_playerBase + Game::Offset::PlayerBase::JumpHeight);
                float gVel = IL2CPP::Read<float>(m_playerBase + Game::Offset::CharacterBase::m_gVelocity);
                float gAcc = IL2CPP::Read<float>(m_playerBase + Game::Offset::CharacterBase::m_gAcc);
                float step = IL2CPP::Read<float>(m_playerBase + Game::Offset::CharacterBase::m_stepSpeed);
                ImGui::Text("Walk %.1f  Run %.1f  Move %.1f  Jump %.1f", walk, run, move, jump);
                ImGui::Text("Step %.1f  Grav %.2f  Acc %.2f", step, gVel, gAcc);
                bool grounded = IL2CPP::Read<bool>(m_playerBase + Game::Offset::CharacterBase::isGrounded);
                bool jumping = IL2CPP::Read<bool>(m_playerBase + Game::Offset::PlayerBase::IsJumping);
                ImGui::Text("Grounded %s  Jumping %s", grounded ? "Y" : "N", jumping ? "Y" : "N");
            }
            ImGui::Spacing(); ImGui::Separator();
            if (ImGui::Button("Force Refresh")) RefreshAddresses();
            ImGui::SameLine();
            ImGui::TextDisabled("Refresh all pointers");
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    ImGui::End();
    ImGui::PopStyleColor(STYLE_COLOR_COUNT);
}

void RenderImGui() {
    Features::Get().RenderMenu();
}
