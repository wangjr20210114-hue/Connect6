import os
import zipfile

files = os.listdir('c6')
file_num = len(files)
zip_files = []
print(len(files))
for i in range(0, file_num, 2000):
    if i + 1999 < file_num:
        zip_files.append(f"{i}-{i+1999}.zip")
    else:
        zip_files.append(f"{i}-{len(files) - 1}.zip")

print(zip_files)

for zip_file in zip_files:
    os.makedirs("zip", exist_ok=True)
    with zipfile.ZipFile(f"zip/{zip_file}", "w") as zf:
        b, e = zip_file.strip(".zip").split("-")
        for i in range(int(b), int(e) + 1):
            zf.write(f"c6/{files[i]}")
            