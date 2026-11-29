# 円周率で特定のところまでに出現しない数字列を探すコード

filename = "100m.txt"  #円周率がある程度書かれたファイル

with open(filename, "r", encoding="utf-8") as f:
    text = f.read()

digits = 5

all = set()

print(len(text) - 4)

for n in range((10**6)):
    chunk = text[n : n + digits]
    all.add(int(chunk))
    if len(all) == 10**digits - 1:
        print(n)
        break

for i in range(10**digits):
    if not (i in all):
        print(i)
        exit()

    
