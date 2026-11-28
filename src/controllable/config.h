// SPDX-FileCopyrightText: 2026 Robert French <frenchrobertm@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

#pragma once

#include <kconfiggroup.h>
#include <ksharedconfig.h>
#include <qstring.h>

using namespace Qt::StringLiterals;

struct Kcminputrc {
    Kcminputrc()
    {
        auto config = KSharedConfig::openConfig(u"kcminputrc"_s);

        RepeatDelay = config->group(u"Keyboard"_s).readEntry(u"RepeatDelay"_s, 600);
        RepeatRate = config->group(u"Keyboard"_s).readEntry(u"RepeatRate"_s, 25);
        if (RepeatRate <= 0)
            RepeatRate = 25; // stop potential divide by 0

        KeyRepeat = config->group(u"Keyboard"_s).readEntry(u"KeyRepeat"_s, u""_s).isEmpty();
    };

    bool KeyRepeat;
    int RepeatDelay;
    int RepeatRate;
};

inline const Kcminputrc &kcminputrc()
{
    static Kcminputrc instance;
    return instance;
}
