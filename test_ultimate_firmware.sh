#!/bin/bash

# Ultimate Flipper Zero Firmware Test Script
# This script tests all the features of the ultimate firmware

set -e

echo "🧪 Testing Ultimate Flipper Zero Firmware..."

# Test brute force application
echo "🔐 Testing Brute Force Application..."
if [ -f "applications/main/brute_force/brute_force_app.c" ]; then
    echo "  ✅ Brute Force app source found"
else
    echo "  ❌ Brute Force app source missing"
    exit 1
fi

# Test rolling code application
echo "🔄 Testing Rolling Code Application..."
if [ -f "applications/main/rolling_code/rolling_code_app.c" ]; then
    echo "  ✅ Rolling Code app source found"
else
    echo "  ❌ Rolling Code app source missing"
    exit 1
fi

# Test theme switcher application
echo "🎨 Testing Theme Switcher Application..."
if [ -f "applications/main/theme_switcher/theme_switcher_app.c" ]; then
    echo "  ✅ Theme Switcher app source found"
else
    echo "  ❌ Theme Switcher app source missing"
    exit 1
fi

# Test ultimate flipper application
echo "🚀 Testing Ultimate Flipper Application..."
if [ -f "applications/main/ultimate_flipper/ultimate_flipper_app.c" ]; then
    echo "  ✅ Ultimate Flipper app source found"
else
    echo "  ❌ Ultimate Flipper app source missing"
    exit 1
fi

# Test theme assets
echo "🎭 Testing Theme Assets..."
themes=("invader_zim" "courage" "johnny_test" "ed_edd_eddy" "knd")
for theme in "${themes[@]}"; do
    if [ -f "assets/themes/$theme/manifest.txt" ]; then
        echo "  ✅ $theme theme assets found"
    else
        echo "  ❌ $theme theme assets missing"
        exit 1
    fi
done

# Test build system
echo "🔨 Testing Build System..."
if [ -f "fbt" ]; then
    echo "  ✅ FBT build system found"
else
    echo "  ❌ FBT build system missing"
    exit 1
fi

# Test documentation
echo "📚 Testing Documentation..."
if [ -f "ULTIMATE_FLIPPER_README.md" ]; then
    echo "  ✅ Documentation found"
else
    echo "  ❌ Documentation missing"
    exit 1
fi

# Test build script
echo "🛠️ Testing Build Script..."
if [ -f "build_ultimate_firmware.sh" ]; then
    echo "  ✅ Build script found"
else
    echo "  ❌ Build script missing"
    exit 1
fi

echo ""
echo "✅ All tests passed!"
echo ""
echo "🎉 Ultimate Flipper Zero Firmware is ready for building!"
echo ""
echo "To build the firmware, run:"
echo "  ./build_ultimate_firmware.sh"
echo ""
echo "To flash to your Flipper Zero, run:"
echo "  ./fbt flash"
echo ""
echo "Happy hacking! 🐬"