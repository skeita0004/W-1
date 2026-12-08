#pragma once

#include <array>

enum class QuickDrawRuleMode
{
    CombinedPenalty,
    FalseStartOnly
};

struct QuickDrawRoundResolution
{
    std::array<int, 4> stockLoss{};
    int winnerPlayer = -1;
    bool hasFalseStart = false;
};

class QuickDrawRules
{
public:
    static QuickDrawRoundResolution Resolve(
        QuickDrawRuleMode mode,
        const std::array<bool, 4>& alive,
        const std::array<bool, 4>& falseStarts,
        const std::array<double, 4>& pressTimes)
    {
        QuickDrawRoundResolution result;

        for (int i = 0; i < 4; ++i)
        {
            if (alive[i] && falseStarts[i])
                result.hasFalseStart = true;
        }

        if (mode == QuickDrawRuleMode::FalseStartOnly && result.hasFalseStart)
        {
            for (int i = 0; i < 4; ++i)
            {
                if (alive[i] && falseStarts[i])
                    result.stockLoss[i] = 1;
            }
            return result;
        }

        double bestTime = 1.0e30;
        for (int i = 0; i < 4; ++i)
        {
            if (!alive[i] || falseStarts[i])
                continue;

            if (pressTimes[i] < bestTime)
            {
                bestTime = pressTimes[i];
                result.winnerPlayer = i;
            }
        }

        for (int i = 0; i < 4; ++i)
        {
            if (!alive[i])
                continue;

            if (falseStarts[i])
                result.stockLoss[i] = 2;
            else if (result.winnerPlayer >= 0 && i != result.winnerPlayer)
                result.stockLoss[i] = 1;
        }

        return result;
    }
};
