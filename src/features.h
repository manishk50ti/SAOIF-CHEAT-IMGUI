#pragma once
#include <cstdint>
#include <vector>
#include <string>

void RenderImGui();

struct IL2List {
    uintptr_t ptr;
    uintptr_t ItemsArr() const;
    int32_t Count() const;
    uintptr_t Get(int i) const;
};

struct BuffSnapshot {
    int32_t buffID;
    int32_t buffType;
    int16_t category;
    float remainTime;
    bool isInfinite;
    bool isDebuff;
};

namespace BuffRVA {
    constexpr uintptr_t RemoveAllBuff = 0x884930;
    constexpr uintptr_t RemoveBuff_ID = 0x884EE0;
    constexpr uintptr_t AddBuff = 0x883210;
}

namespace BuffOffset {
    constexpr uintptr_t Category = 0x10;
    constexpr uintptr_t BuffID = 0x14;
    constexpr uintptr_t BuffLevel = 0x18;
    constexpr uintptr_t RemainTime = 0x20;
    constexpr uintptr_t BuffType = 0x3C;
    constexpr uintptr_t IsTimeInfinity = 0x4C;
    constexpr uintptr_t StackNum = 0x4A;
    constexpr uintptr_t Rank = 0x50;
}

namespace BuffCtrlOffset {
    constexpr uintptr_t m_BuffList = 0x20;
    constexpr uintptr_t AwakeningLevel = 0x40;
}

class Features {
public:
    static Features& Get();

    void ApplyAll();
    void RefreshAddresses();
    void RenderMenu();

    bool IsPlayerFound() const { return m_playerBase != 0; }

    bool m_bGodMode = false;
    bool m_bInfSP = false;
    bool m_bInfMaxHP = false;
    bool m_bSuperRecoverySP = false;
    bool m_bAlwaysMaxHpRate = false;

    bool m_bCustomWalk = false;
    bool m_bCustomRun = false;
    bool m_bCustomDash = false;
    bool m_bCustomStepSpeed = false;
    bool m_bNoClip = false;
    bool m_bSuperGravity = false;
    bool m_bIgnoreMove = false;
    bool m_bAlwaysGrounded = false;

    float m_fWalkSpeed = 5.0f;
    float m_fRunSpeed = 10.0f;
    float m_fDashSpeed = 20.0f;
    float m_fStepSpeed = 2.0f;
    float m_fGravityVel = -9.81f;
    float m_fGravityAcc = -9.81f;

    bool m_bNoCooldown = false;
    bool m_bOneHitKill = false;
    bool m_bRemoveDebuff = false;
    bool m_bDamageMultiplier = false;
    float m_fDamageMult = 1.0f;

    bool m_bInfiniteBuffTime = false;
    bool m_bAutoRemoveDebuff = false;
    bool m_bShowBuffList = true;
    int m_pendingRemoveBuffID = -1;
    bool m_bRequestRemoveAll = false;

    bool m_bShowPlayerInfo = true;
    bool m_bMenuOpen = true;
    bool m_bShowFPS = false;

    uintptr_t m_playerBase = 0;
    uintptr_t m_playerParam = 0;
    uintptr_t m_buffController = 0;

    std::vector<BuffSnapshot> m_buffSnapshots;

private:
    Features() = default;

    void ApplyGodMode();
    void ApplyInfSP();
    void ApplyInfMaxHP();
    void ApplySuperRecoverySP();
    void ApplyAlwaysMaxHpRate();
    void ApplyCustomWalk();
    void ApplyCustomRun();
    void ApplyCustomDash();
    void ApplyCustomStepSpeed();
    void ApplyNoCooldown();
    void ApplyOneHitKill();
    void ApplyDamageMultiplier();
    void ApplyRemoveDebuff();
    void ApplyNoClip();
    void ApplySuperGravity();
    void ApplyIgnoreMove();
    void ApplyAlwaysGrounded();

    void ApplyInfiniteBuffTime();
    void ApplyAutoRemoveDebuff();
    void PollBuffList();
    void CallRemoveAllBuff();
    void CallRemoveBuff(int buffID);

    uintptr_t GetBuffController();
};
