#!/bin/bash
set -e

NAME=conducteo
VERSION=$(cat VERSION)

export DEBEMAIL="clement.marcel@nwanda.fr"
export DEBFULLNAME="C. Marcel"

cd ..

echo "Generate source tarball"
git -C ${NAME}-${VERSION} archive \
  --format=tar.gz \
  --prefix=${NAME}-${VERSION}/ \
  v${VERSION} \
  -- . ':(exclude)install/windows' \
  ':(exclude)debian' \
  ':(exclude)deps' \
  ':(exclude)resources/windows' \
  ':(exclude)WinInstaller.cmake' \
  ':(exclude)MacInstaller.cmake' \
  ':(exclude)RefreshIcon.nsh' \
  ':(exclude)FileAssociation.nsh' \
  ':(exclude)build-deb.sh' \
  ':(exclude)resources/conducteo.icns' \
  ':(exclude)resources/icon.ico' \
  ':(exclude)resources/license.txt' \
  > ${NAME}_${VERSION}.orig.tar.gz

echo "Build Debian"
cd ${NAME}-${VERSION}

if [ "$1" = "source" ]; then
    debuild -S -us -uc
else
    debuild -us -uc
fi

echo "Done."
