#!/usr/bin/env sh
set -eu

REQUIRED_PKGS="cmake g++ make qt6-base-dev libqt6widgets6 libgl1-mesa-dev"

if command -v apt-get > /dev/null 2>&1; then
    PKG_MANAGER="apt-get"
elif command -v apt > /dev/null 2>&1; then
    PKG_MANAGER="apt"
else
    echo "This helper only supports Debian/Ubuntu package managers."
    echo "Install manually: $REQUIRED_PKGS"
    exit 1
fi

echo "Installing development dependencies: $REQUIRED_PKGS"
sudo "$PKG_MANAGER" update
sudo "$PKG_MANAGER" install -y $REQUIRED_PKGS
