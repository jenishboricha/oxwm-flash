#!/bin/sh
set -e

echo "==> Building oxwm-flash..."
make

echo
echo "==> Installing to /usr/local/bin..."
sudo make install

echo
echo "✓ Installation complete!"
echo
echo "You can now run:"
echo "  oxwm-flash"
