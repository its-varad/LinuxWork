#!/bin/bash
set -e

# Create disk images
for fs in ext4 xfs btrfs; do
    dd if=/dev/zero of=${fs}_test.img bs=1G count=4
    mkfs.${fs} -F ${fs}_test.img
    mkdir -p /mnt/${fs}
    mount -o loop ${fs}_test.img /mnt/${fs}
done

echo "Filesystems prepared and mounted."
