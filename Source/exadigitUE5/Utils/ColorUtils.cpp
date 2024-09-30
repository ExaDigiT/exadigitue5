// see COPYRIGHT file.


#include "ColorUtils.h"
#include "Math/UnrealMathUtility.h"

FLinearColor UColorUtils::GetDistinguishableColor(int32 n)
{
    // Use a larger number of colors for better distribution
    float Hue = FMath::Fmod(static_cast<float>(n) * 137.508f, 360.0f); // Use a golden ratio multiplier for better spread
    float Saturation = 0.7f; // Moderate saturation
    float Lightness = 0.5f;  // Fixed lightness for vibrant colors

    // Convert HSL to RGB
    float C = (1 - FMath::Abs(2 * Lightness - 1)) * Saturation;
    float X = C * (1 - FMath::Abs(FMath::Fmod(Hue * 6.0f, 2.0f) - 1.0f));
    float m = Lightness - C / 2.0f;

    float R, G, B;

    if (Hue < 60.0f) {
        R = C; G = X; B = 0;
    }
    else if (Hue < 120.0f) {
        R = X; G = C; B = 0;
    }
    else if (Hue < 180.0f) {
        R = 0; G = C; B = X;
    }
    else if (Hue < 240.0f) {
        R = 0; G = X; B = C;
    }
    else if (Hue < 300.0f) {
        R = X; G = 0; B = C;
    }
    else {
        R = C; G = 0; B = X;
    }

    // Adjust by m
    R += m;
    G += m;
    B += m;

    // Ensure values are clamped between 0 and 1
    return FLinearColor(FMath::Clamp(R, 0.0f, 1.0f), FMath::Clamp(G, 0.0f, 1.0f), FMath::Clamp(B, 0.0f, 1.0f));
}
