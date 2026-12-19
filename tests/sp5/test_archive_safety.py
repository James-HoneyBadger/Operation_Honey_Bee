# SPDX-License-Identifier: MIT
"""Verify ZIP extraction safety and verify() checksum validation."""
from pathlib import Path
import hashlib
import tempfile
import unittest
import zipfile
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))
import build_media


class ArchiveSafetyTests(unittest.TestCase):
    """Test ZIP extraction safety and verify() checksum validation."""

    def test_safe_nested_files_extract(self):
        """Verify safe nested files are extracted with exact bytes."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / "safe.zip"

            # Create a safe ZIP with nested structure
            with zipfile.ZipFile(src, 'w') as z:
                z.writestr("dir1/file1.txt", "content1")
                z.writestr("dir2/subdir/file2.txt", "content2")
                z.writestr("simple.txt", "root content")

            dest = root / "extract_dest"
            build_media.unpack_zip(src, dest)

            # Verify exact bytes
            self.assertTrue((dest / "dir1" / "file1.txt").exists())
            self.assertEqual((dest / "dir1" / "file1.txt").read_bytes(), b"content1")
            self.assertTrue((dest / "dir2" / "subdir" / "file2.txt").exists())
            self.assertEqual((dest / "dir2" / "subdir" / "file2.txt").read_bytes(), b"content2")
            self.assertTrue((dest / "simple.txt").exists())
            self.assertEqual((dest / "simple.txt").read_bytes(), b"root content")

    def test_zip_with_dotdot_traversal_rejected(self):
        """Verify ZIP with ../ traversal is rejected before any extraction."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / "unsafe_dotdot.zip"

            # Create a ZIP that tries to escape via ../
            with zipfile.ZipFile(src, 'w') as z:
                z.writestr("safe/file.txt", "should not extract")
                # Add unsafe member that escapes destination
                z.writestr("../escape.txt", "escaped content")

            dest = root / "extract_dest"

            # Should raise SystemExit before any extraction
            with self.assertRaises(SystemExit) as context:
                build_media.unpack_zip(src, dest)

            # Verify no files were extracted outside destination
            self.assertFalse((root / "escape.txt").exists())
            self.assertFalse(dest.exists())
            if dest.exists():
                self.assertEqual(len(list(dest.iterdir())), 0)

    def test_zip_with_absolute_path_rejected(self):
        """Verify ZIP with absolute path member is rejected before any extraction."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / "unsafe_absolute.zip"

            # Create a ZIP with absolute path member
            with zipfile.ZipFile(src, 'w') as z:
                z.writestr("safe/file.txt", "should not extract")
                # Add unsafe member with absolute path
                abs_path = str(Path(tmp) / "absolute_escape.txt")
                z.writestr(abs_path, "escaped content")

            dest = root / "extract_dest"

            # Should raise SystemExit before any extraction
            with self.assertRaises(SystemExit) as context:
                build_media.unpack_zip(src, dest)

            # Verify no files were extracted outside destination
            self.assertFalse((Path(tmp) / "absolute_escape.txt").exists())
            self.assertFalse(dest.exists())

    def test_mixed_safe_and_unsafe_member_rejected(self):
        """Verify ZIP containing both safe and later unsafe member is rejected."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / "mixed.zip"

            # Create a ZIP where safe file comes first, then unsafe
            with zipfile.ZipFile(src, 'w') as z:
                z.writestr("safe/file.txt", "safe content")
                z.writestr("../escape.txt", "escaped content")

            dest = root / "extract_dest"

            # Should raise SystemExit on the unsafe member before extracting safe file
            with self.assertRaises(SystemExit) as context:
                build_media.unpack_zip(src, dest)

            # Verify no files were extracted at all
            self.assertFalse((dest / "safe" / "file.txt").exists())
            self.assertFalse((root / "escape.txt").exists())

    def test_verify_checksum_mismatch_rejected(self):
        """Verify verify() rejects files with wrong checksum."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)

            # Create a file with known content
            test_file = root / "testfile.txt"
            test_file.write_bytes(b"test content")

            # Calculate actual SHA256
            actual_hash = hashlib.sha256(b"test content").hexdigest()

            # Create manifest with wrong hash
            manifest_path = root / "wrong_manifest.txt"
            manifest_path.write_text(f"{hashlib.sha256(b'different content').hexdigest()} testfile.txt\n")

            # Should raise SystemExit for checksum mismatch
            with self.assertRaises(SystemExit) as context:
                build_media.verify(root, build_media.manifest(manifest_path))

            # Verify file content unchanged
            self.assertEqual(test_file.read_bytes(), b"test content")

    def test_verify_missing_file_rejected(self):
        """Verify verify() rejects missing files."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)

            # Create a manifest referencing a file that doesn't exist
            manifest_path = root / "missing_manifest.txt"
            manifest_path.write_text(f"{hashlib.sha256(b'missing').hexdigest()} nonexistent.txt\n")

            # Should raise SystemExit for missing file
            with self.assertRaises(SystemExit) as context:
                build_media.verify(root, build_media.manifest(manifest_path))

    def test_verify_correct_checksum_accepted(self):
        """Verify verify() accepts files with correct checksum."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)

            # Create a file with known content
            test_file = root / "testfile.txt"
            test_file.write_bytes(b"test content")

            # Calculate actual SHA256
            actual_hash = hashlib.sha256(b"test content").hexdigest()

            # Create manifest with correct hash
            manifest_path = root / "correct_manifest.txt"
            manifest_path.write_text(f"{actual_hash} testfile.txt\n")

            # Should not raise SystemExit
            self.assertEqual(build_media.verify(root, build_media.manifest(manifest_path)), None)

    def test_verify_missing_file_in_correct_manifest(self):
        """Verify verify() rejects when file is missing but hash is correct."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)

            # Create a manifest referencing a file that doesn't exist
            manifest_path = root / "missing_manifest.txt"
            # Use a valid hash format but for non-existent file
            fake_hash = hashlib.sha256(b"test").hexdigest()
            manifest_path.write_text(f"{fake_hash} nonexistent.txt\n")

            # Should raise SystemExit for missing file
            with self.assertRaises(SystemExit) as context:
                build_media.verify(root, build_media.manifest(manifest_path))


if __name__ == "__main__":
    unittest.main()
