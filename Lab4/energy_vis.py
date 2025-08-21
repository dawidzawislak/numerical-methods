import matplotlib.pyplot as plt

filename = input("Podaj nazwe pliku z wartosciami energi: ")

file = open(filename)

ys = []

for line in file:
    ys.append(float(line.strip()))

plt.plot(ys)

plt.show()