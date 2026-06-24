import os
import re

root_dir = "c:/Tucano Engine/TucanoEngine-main"
# Exclude list: 3rdPartyLibs (never touch external libs), devtools (.packages), .git
exclude_dirs = [".git", ".packages", "3rdPartyLibs", "build", "devtools", ".system_generated"]

def should_exclude(path):
    path_norm = path.replace("\\", "/") + "/"
    for ex in exclude_dirs:
        if f"/{ex}/" in path_norm:
            return True
    return False

def replace_content(filepath):
    try:
        with open(filepath, 'r', encoding='utf-8') as f:
            content = f.read()
    except UnicodeDecodeError:
        return False

    orig_content = content
    
    # Simple replacements
    content = content.replace("Tucano", "Tucano")
    content = content.replace("tucano", "tucano")
    content = content.replace("TUCANO", "TUCANO")
    
    # Prefix replacements (careful with regex boundaries)
    content = re.sub(r'\bdag_', 'tuc_', content)
    
    if content != orig_content:
        with open(filepath, 'w', encoding='utf-8', newline='') as f:
            f.write(content)
        return True
    return False

print("Step 1: Renaming file contents...")
renamed_files_count = 0
for root, dirs, files in os.walk(root_dir):
    if should_exclude(root):
        continue
    for file in files:
        if file.endswith(('.h', '.cpp', '.c', '.hpp', '.jam', '.py', '.das', '.nut', '.blk', '.json', '.xml', '.cmd', '.bat', '.txt', '.md', '.hrc', '.manifest', '.plist', '.gradle')):
            filepath = os.path.join(root, file)
            if replace_content(filepath):
                renamed_files_count += 1
print(f"Contents modified in {renamed_files_count} files.")

print("Step 2: Renaming directories (bottom-up)...")
renamed_dirs_count = 0
for root, dirs, files in os.walk(root_dir, topdown=False):
    if should_exclude(root):
        continue
    for d in dirs:
        if "tucano" in d.lower() or d.startswith("tuc_") or d.startswith("Tucano"):
            old_path = os.path.join(root, d)
            new_name = d.replace("Tucano", "Tucano").replace("tucano", "tucano").replace("TUCANO", "TUCANO")
            if new_name.startswith("tuc_"):
                new_name = new_name.replace("tuc_", "tuc_", 1)
            new_path = os.path.join(root, new_name)
            try:
                os.rename(old_path, new_path)
                renamed_dirs_count += 1
            except Exception as e:
                print(f"Error renaming dir {old_path}: {e}")
print(f"Renamed {renamed_dirs_count} directories.")

print("Step 3: Renaming files...")
renamed_file_names_count = 0
for root, dirs, files in os.walk(root_dir):
    if should_exclude(root):
        continue
    for f in files:
        if "tucano" in f.lower() or f.startswith("tuc_") or f.startswith("Tucano"):
            old_path = os.path.join(root, f)
            new_name = f.replace("Tucano", "Tucano").replace("tucano", "tucano").replace("TUCANO", "TUCANO")
            if new_name.startswith("tuc_"):
                new_name = new_name.replace("tuc_", "tuc_", 1)
            new_path = os.path.join(root, new_name)
            try:
                os.rename(old_path, new_path)
                renamed_file_names_count += 1
            except Exception as e:
                print(f"Error renaming file {old_path}: {e}")
print(f"Renamed {renamed_file_names_count} files.")

# Step 4: Rename root directory
print("Step 4: Renaming root directory...")
parent_dir = os.path.dirname(root_dir)
new_root_dir = os.path.join(parent_dir, "TucanoEngine-main")
try:
    os.rename(root_dir, new_root_dir)
    print(f"Root directory renamed to {new_root_dir}")
except Exception as e:
    print(f"Error renaming root dir: {e}")

print("Hard fork refactor script completed successfully!")
