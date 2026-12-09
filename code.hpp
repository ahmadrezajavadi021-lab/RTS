// در Unit.cpp (یا یک هدر کمکی)
namespace {

enum class RES_FLAG : uint8_t
{
    NONE       = 0,
    WITH_LEVEL = 1 << 0,   // lvl_m1 * increase اضافه شود
    WITH_BUFF  = 1 << 1    // get_buff_debuff_delta اضافه شود
};

inline RES_FLAG operator|(RES_FLAG a, RES_FLAG b)
{   return static_cast<RES_FLAG>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));}

inline bool has(RES_FLAG f, RES_FLAG bit)
{   return (static_cast<uint8_t>(f) & static_cast<uint8_t>(bit)) != 0;}

} // namespace

float Unit::apply_research_float(
    RES_INDEX idx,
    Stat_float& stat,
    RES_FLAG flags,
    EFFECT buff_effect)
{
    auto wall = wallet.lock();
    if (!wall) return stat.early;

    const auto& r = common.res[ri(idx)];
    const uint8_t level = wall->get_research_level(r.resear);

    float imp = 0.0f;
    if (r.mode == EFFECT_MODE::SUM)
        imp = (level * r.per_level / 100.0f);
    else if (r.mode == EFFECT_MODE::PERCENTAGE)
        imp = (stat.early * level * r.per_level / 100.0f);

    float result = stat.early + imp;
    if (has(flags, RES_FLAG::WITH_BUFF))
        result += get_buff_debuff_delta(buff_effect);
    return result;
}

float Unit::apply_research_float(
    RES_INDEX idx,
    Stat_float& stat,
    RES_FLAG flags,
    EFFECT buff_effect)
{
    auto wall = wallet.lock();
    if (!wall) return stat.early;

    const auto& r = common.res[ri(idx)];
    const uint8_t level = wall->get_research_level(r.resear);

    float imp = 0.0f;
    if (r.mode == EFFECT_MODE::SUM)
        imp = (level * r.per_level / 100.0f);
    else if (r.mode == EFFECT_MODE::PERCENTAGE)
        imp = (stat.early * level * r.per_level / 100.0f);

    float result = stat.early + imp;
    if (has(flags, RES_FLAG::WITH_BUFF))
        result += get_buff_debuff_delta(buff_effect);
    return result;
}

uint32_t Unit::apply_research_uint(
    RES_INDEX idx,
    uint32_t early,
    uint32_t increase,
    uint8_t lvl_m1,
    RES_FLAG flags,
    EFFECT buff_effect)
{
    auto wall = wallet.lock();
    if (!wall) return early;

    const auto& r = common.res[ri(idx)];
    const uint8_t level = wall->get_research_level(r.resear);

    uint32_t imp = 0;
    if (r.mode == EFFECT_MODE::SUM)
        imp = static_cast<uint32_t>(level * r.per_level);
    else if (r.mode == EFFECT_MODE::PERCENTAGE)
        imp = static_cast<uint32_t>(early * level * r.per_level / 100);

    uint32_t result = early + imp;
    if (has(flags, RES_FLAG::WITH_LEVEL))
        result += lvl_m1 * increase;
    if (has(flags, RES_FLAG::WITH_BUFF))
    {
        int32_t delta = get_buff_debuff_delta(buff_effect);
        if (delta < 0 && static_cast<uint32_t>(-delta) > result)
            result = 0;   // جلوگیری از underflow
        else
            result = static_cast<uint32_t>(static_cast<int64_t>(result) + delta);
    }
    return result;
}

void Unit::recompute_stats()
{
    auto wall = wallet.lock();
    if (!wall) return;

    const uint8_t lvl_m1 = (common.Relevant_LVL > 0) ? (common.Relevant_LVL - 1) : 0;

    // ── نوع A: Stat_float ──────────────────────────────────
    common.attack_range.current  = apply_research_float(RES_INDEX::ATTACK_RANGE,  common.attack_range,  RES_FLAG::NONE, EFFECT::ATTACK_SPEED);
    common.attack_speed.current  = apply_research_float(RES_INDEX::ATTACK_SPEED,  common.attack_speed,  RES_FLAG::WITH_BUFF, EFFECT::ATTACK_SPEED);
    common.block_attack.current  = apply_research_float(RES_INDEX::BLOCK_ATTACK,  common.block_attack,  RES_FLAG::NONE, EFFECT::BLOCK_LIGHT);
    common.block_light.current   = apply_research_float(RES_INDEX::BLOCK_LIGHT,   common.block_light,   RES_FLAG::WITH_BUFF, EFFECT::BLOCK_LIGHT);

    // ── نوع B: Stat_Growth (با لول + buff) ────────────────
    common.defense.current            = apply_research_uint(RES_INDEX::DEFENSE,            common.defense.early,            common.defense.increase,            lvl_m1, RES_FLAG::WITH_LEVEL | RES_FLAG::WITH_BUFF, EFFECT::DEFENSE);
    common.magical_resistance.current = apply_research_uint(RES_INDEX::MAGICAL_RESISTANCE, common.magical_resistance.early, common.magical_resistance.increase, lvl_m1, RES_FLAG::WITH_LEVEL | RES_FLAG::WITH_BUFF, EFFECT::MAGICAL_RESISTANCE);
    common.physical_resistance.current= apply_research_uint(RES_INDEX::PHYSICAL_RESISTANCE,common.physical_resistance.early,common.physical_resistance.increase,lvl_m1, RES_FLAG::WITH_LEVEL | RES_FLAG::WITH_BUFF, EFFECT::PHYSICAL_RESISTANCE);
    common.power.current              = apply_research_uint(RES_INDEX::POWER,              common.power.early,              common.power.increase,              lvl_m1, RES_FLAG::WITH_LEVEL | RES_FLAG::WITH_BUFF, EFFECT::POWER);
    common.power_magic.current        = apply_research_uint(RES_INDEX::POWER_MAGIC,        common.power_magic.early,        common.power_magic.increase,        lvl_m1, RES_FLAG::WITH_LEVEL | RES_FLAG::WITH_BUFF, EFFECT::POWER_MAGIC);
    common.speed.current              = apply_research_uint(RES_INDEX::SPEED,              common.speed.early,              common.speed.increase,              lvl_m1, RES_FLAG::WITH_LEVEL | RES_FLAG::WITH_BUFF, EFFECT::SPEED);

    // ── نوع B: restore (بدون لول، بدون buff) ─────────────
    common.HP.restore.current = apply_research_uint(RES_INDEX::HP_RESTORE, common.HP.restore.early, 0, 0, RES_FLAG::NONE, EFFECT::HEALTH);
    common.MP.restore.current = apply_research_uint(RES_INDEX::MP_RESTORE, common.MP.restore.early, 0, 0, RES_FLAG::NONE, EFFECT::MANA);

    // ── نوع C: HP.maximum / MP.maximum (با لول + buff) ────
    common.HP.maximum = apply_research_uint(RES_INDEX::HEALTH, common.HP.early, common.HP.increase, lvl_m1, RES_FLAG::WITH_LEVEL | RES_FLAG::WITH_BUFF, EFFECT::HEALTH);
    common.MP.maximum = apply_research_uint(RES_INDEX::MANA,   common.MP.early, common.MP.increase, lvl_m1, RES_FLAG::WITH_LEVEL | RES_FLAG::WITH_BUFF, EFFECT::MANA);

    // ── hero_effect (یک بار) ──────────────────────────────
    auto effect = wall->hero_effect();
    if (!common.ok || effect.has_value())
    {
        if (effect.has_value())
        {
            switch (*effect)
            {
                case EFFECT_HERO::IQ:
                    common.Required_LVL = static_cast<uint8_t>(lvlexp(common.rank)[0] * 2);
                    break;
                case EFFECT_HERO::LEVEL:
                    if (static_cast<uint8_t>(common.IQ) + 1 > static_cast<uint8_t>(AI_BEHAVIOR::ADAPTIVE))
                        common.IQ = AI_BEHAVIOR::ADAPTIVE;
                    else
                        common.IQ = static_cast<AI_BEHAVIOR>(static_cast<uint8_t>(common.IQ) + 1);
                    break;
            }
        }
        common.ok = true;
    }
}
