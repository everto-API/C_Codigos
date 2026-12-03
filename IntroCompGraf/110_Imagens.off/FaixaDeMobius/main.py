import math
import random

R     = 2      # Raio do caminho da faixa
n, m  = 3, 40  # Largura da faixa; Comprimento

vertices = []
for i in range(n):

    for j in range(m):
        
        theta = j * 2 * math.pi / m

        # (i - 1) = -1, 0 e 1
        d = (R + (i - 1) * math.cos(theta / 2))

        vertices.append((d * math.cos(theta), d * math.sin(theta), (i - 1) * math.sin(theta / 2)))

faces = []
for i in range(n - 1):
    
    for j in range(m):
        
        if j < m - 1:
            # Caso normal
            faces.append((i * m + j, (i + 1) * m + j, (i + 1) * m + j + 1, i * m + j + 1))
        else:
            # ùltima face da faixa
            # Como a face está virada de cabeça para baixo, a linha se liga à linha ESPELHADA
            faces.append((i * m + j, (i + 1) * m + j, (n - 2 - i) * m, (n - 1 - i) * m))

with open("dadosMobius.off", "w") as f:
    f.write("OFF\n")
    f.write(f"{len(vertices)} {len(faces)} 0\n")

    for x, y, z in vertices:
        f.write(f"{x:.6f} {y:.6f} {z:.6f}\n")

    for a, b, c, d in faces:
        f.write(f"4 {a} {b} {c} {d} {random.randint(0, 1)} {random.randint(0, 1)} {random.randint(0, 1)}\n")
