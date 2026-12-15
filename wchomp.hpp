#ifndef WCHOMPH
#define WCHOMPH

struct WChomp_NameValuePair
{
    const char *name;
    int32_t value;
};

class WChomp
{
public:
    static int32_t skip(const char *&pc, const char *skip = " \t")
    {
        int32_t ret = 0;
        while (*pc && strchr(skip, *pc))
        {
            pc++;
            ret++;
        }
        return ret;
    }
    static bool chomp(const char *&pc, const char *prefix, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        if (memcmp(pc, prefix, strlen(prefix)))
            return false;
        pc += strlen(prefix);
        return true;
    }
    static bool chomp(const char *&pc, int32_t &chosenOptionIndex, const char **options, int32_t optionCount, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        for (int32_t i = 0; i < optionCount; i++)
        {
            if (!memcmp(pc, options[i], strlen(options[i])))
            {
                pc += strlen(options[i]);
                chosenOptionIndex = i;
                return true;
            }
        }
        return false;
    }
    static bool chomp(const char *&pc, WChomp_NameValuePair &chosenOption, const WChomp_NameValuePair *options, int32_t optionCount, bool skipFirst = false, bool allowDirectValue = true)
    {
        if (skipFirst)
            skip(pc);
        for (int32_t i = 0; i < optionCount; i++)
        {
            if (!memcmp(pc, options[i].name, strlen(options[i].name)))
            {
                pc += strlen(options[i].name);
                chosenOption = options[i];
                return true;
            }
        }
        if (!allowDirectValue)
            return false;
        int32_t v;
        const char *_pc = pc;
        if (!chomp(_pc, v))
            return false;
        for (int32_t i = 0; i < optionCount; i++)
        {
            if (options[i].value == v)
            {
                pc = _pc;
                chosenOption = options[i];
                return true;
            }
        }
        return false;
    }
    static bool chomp(const char *&pc, int32_t &chosenOptionValue, const WChomp_NameValuePair *options, int32_t optionCount, bool skipFirst = false, bool allowDirectValue = true)
    {
        if (skipFirst)
            skip(pc);
        for (int32_t i = 0; i < optionCount; i++)
        {
            if (!memcmp(pc, options[i].name, strlen(options[i].name)))
            {
                pc += strlen(options[i].name);
                chosenOptionValue = options[i].value;
                return true;
            }
        }
        if (!allowDirectValue)
            return false;
        int32_t v;
        const char *_pc = pc;
        if (!chomp(_pc, v))
            return false;
        for (int32_t i = 0; i < optionCount; i++)
        {
            if (options[i].value == v)
            {
                pc = _pc;
                chosenOptionValue = options[i].value;
                return true;
            }
        }
        return false;
    }
    static bool chomp(const char *&pc, uint8_t &v, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        char *end = (char *)&pc;
        const uint32_t _v = strtoul(pc, &end, 10);
        if (errno || pc == end || _v > 0xff)
            return false;
        pc = (const char *)end;
        v = (uint8_t)_v;
        return true;
    }
    static bool chomp(const char *&pc, uint16_t &v, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        char *end = (char *)&pc;
        const uint32_t _v = strtoul(pc, &end, 10);
        if (errno || pc == end || _v > 0xffff)
            return false;
        pc = (const char *)end;
        v = (uint16_t)_v;
        return true;
    }
    static bool chomp(const char *&pc, uint32_t &v, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        char *end = (char *)&pc;
        const uint32_t _v = strtoul(pc, &end, 10);
        if (errno || pc == end)
            return false;
        pc = (const char *)end;
        v = _v;
        return true;
    }
    static bool chomp(const char *&pc, uint64_t &v, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        char *end = (char *)&pc;
        const uint64_t _v = strtoull(pc, &end, 10);
        if (errno || pc == end)
            return false;
        pc = (const char *)end;
        v = _v;
        return true;
    }
    static bool chomp(const char *&pc, int8_t &v, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        char *end = (char *)&pc;
        const int32_t _v = strtol(pc, &end, 10);
        if (errno || pc == end || _v & 0x7fffff80)
            return false;
        pc = (const char *)end;
        v = int8_t(_v);
        return true;
    }
    static bool chomp(const char *&pc, int16_t &v, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        char *end = (char *)&pc;
        const int32_t _v = strtol(pc, &end, 10);
        if (errno || pc == end || _v & 0x7fff8000)
            return false;
        pc = (const char *)end;
        v = int16_t(_v);
        return true;
    }
    static bool chomp(const char *&pc, int32_t &v, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        char *end = (char *)&pc;
        const int32_t _v = strtol(pc, &end, 10);
        if (errno || pc == end)
            return false;
        pc = (const char *)end;
        v = _v;
        return true;
    }
    static bool chomp(const char *&pc, int64_t &v, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        char *end = (char *)&pc;
        const int64_t _v = strtoll(pc, &end, 10);
        if (errno || pc == end)
            return false;
        pc = (const char *)end;
        v = _v;
        return true;
    }
    static bool chomp(const char *&pc, float_t &v, bool skipFirst = false)
    {
        if (skipFirst)
            skip(pc);
        char *end = (char *)&pc;
        const float_t _v = strtof(pc, &end);
        if (errno || pc == end)
            return false;
        pc = (const char *)end;
        v = _v;
        return true;
    }
};

#endif
