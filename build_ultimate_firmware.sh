#!/bin/bash

# Ultimate Flipper Zero Firmware Build Script
# This script builds the ultimate firmware with all features

set -e

echo "🚀 Building Ultimate Flipper Zero Firmware..."

# Check if we're in the right directory
if [ ! -f "fbt" ]; then
    echo "❌ Error: Please run this script from the Flipper Zero firmware root directory"
    exit 1
fi

# Clean previous builds
echo "🧹 Cleaning previous builds..."
./fbt clean

# Build the firmware
echo "🔨 Building firmware..."
./fbt

# Build individual applications
echo "📱 Building applications..."

# Build brute force app
echo "  - Building Brute Force application..."
./fbt fap_brute_force

# Build rolling code app
echo "  - Building Rolling Code application..."
./fbt fap_rolling_code

# Build theme switcher app
echo "  - Building Theme Switcher application..."
./fbt fap_theme_switcher

# Build ultimate flipper app
echo "  - Building Ultimate Flipper application..."
./fbt fap_ultimate_flipper

# Create asset packs
echo "🎨 Creating asset packs..."
mkdir -p /ext/themes
cp -r assets/themes/* /ext/themes/

# Create documentation
echo "📚 Creating documentation..."
cp ULTIMATE_FLIPPER_README.md /ext/

echo "✅ Build complete!"
echo ""
echo "🎉 Ultimate Flipper Zero Firmware is ready!"
echo ""
echo "📁 Files created:"
echo "  - Firmware: firmware.bin"
echo "  - Applications: /ext/apps/"
echo "  - Themes: /ext/themes/"
echo "  - Documentation: /ext/ULTIMATE_FLIPPER_README.md"
echo ""
echo "🔧 To flash to your Flipper Zero:"
echo "  ./fbt flash"
echo ""
echo "🎮 To flash via USB:"
echo "  ./fbt flash_usb"
echo ""
echo "Happy hacking! 🐬"