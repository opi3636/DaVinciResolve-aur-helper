pkgname=davinci-resolve-aur-helper
pkgver=1.0.0
pkgrel=1
pkgdesc="A C++ helper tool to automate the goofy davinci-resolve PKGBUILD"
arch=('x86_64')
url="https://github.com/opi3636/DaVinciResolve-aur-helper"
license=('MIT')
depends=('curl' 'base-devel')
makedepends=('cmake' 'git')
source=("git+https://github.com/opi3636/DaVinciResolve-aur-helper.git")
sha256sums=('SKIP')

pkgver() {
    cd "$srcdir/DaVinciResolve-aur-helper"
    printf "r%s.%s" "$(git rev-list --count HEAD)" "$(git rev-parse --short HEAD)"
}

build() {
    cd "$srcdir/DaVinciResolve-aur-helper"

    # Create build directory
    mkdir -p build
    cd build

    # Configure with cmake
    cmake .. \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/usr

    # Build
    make
}

package() {
    cd "$srcdir/DaVinciResolve-aur-helper/build"

    # Install the binary
    install -Dm755 "dr-aur" "$pkgdir/usr/bin/dr-aur"

    # Install documentation if it exists
    cd "$srcdir/DaVinciResolve-aur-helper"
    if [ -f README.md ]; then
        install -Dm644 README.md "$pkgdir/usr/share/doc/$pkgname/README.md"
    fi
}
