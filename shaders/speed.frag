
#version 330 core

in vec2 TexCoords;
out vec4 FragColor;

uniform float speed;
uniform float time;
uniform float isDashing;

// Deterministic pseudo-random function
float hash(float value) {
    return fract(sin(value * 127.1) * 43758.5453);
}

void main() {
    // Center the coordinates and account for screen aspect ratio
    vec2 centered = (TexCoords - 0.5) * vec2(1.0, 0.75);

    float distanceFromCenter = length(centered);
    float angle = atan(centered.y, centered.x);

    // Normalize the angle into a range between 0 and 1
    float angle01 = angle / 6.28318 + 0.5;

    // Divide the screen into angular sections
    float streakCount = 28.0;
    float streakPosition = angle01 * streakCount;

    float streakID = floor(streakPosition);
    float localAngle = fract(streakPosition);

    // Give each streak its own random characteristics
    float randomOffset = mix(0.2, 0.8, hash(streakID));
    float randomBrightness = mix(0.45, 1.0, hash(streakID + 10.0));
    float randomLength = mix(0.12, 0.35, hash(streakID + 20.0));

    // Some sections don't have a streak at all
    float visibility = step(0.22, hash(streakID + 30.0));

    // Angilar Distance from the streak's center postion
    float angularDistance = abs(localAngle - randomOffset);

    float streakWidth = mix(0.008, 0.018, hash(streakID + 40.0));

    float streak = 1.0 - smoothstep(streakWidth, streakWidth + 0.012, angularDistance);

    // Animate streak segments outward from the center
    float animationSpeed = 0.5 + speed * 2.0 + isDashing * 3.0;

    float radialPosition = fract(distanceFromCenter * 6.0 - time * animationSpeed + hash(streakID + 50.0));

    // Give each streak a different length
    float lengthMask = smoothstep(0.0, 0.04, radialPosition) * (1.0 - smoothstep(randomLength, randomLength + 0.06, radialPosition));

    // Fade the effect near the center and screen edges
    float centerFade = smoothstep(0.25, 0.40, distanceFromCenter);
    float edgeFade = 1.0 - smoothstep(0.48, 0.62, distanceFromCenter);

    // Make the effect respond to player speed
    float speedIntensity = smoothstep(0.1, 0.8, speed);

    // Make the effect respond to player dash
    float dashIntensity = mix(1.0, 2.5, isDashing);
    speedIntensity *= dashIntensity;

    float intensity = streak * lengthMask * visibility * randomBrightness * centerFade * edgeFade * speedIntensity * 0.55;

    FragColor = vec4(1.0, 1.0, 1.0, intensity);
}
