import math
import random

R, r  = 10, 5     # Raio maior; raio menor
n, m  = 50, 50    # Quantidade de aros; Quantidade dentro de um aro

vertices = []
for i in range(n):

    t = i * 2 * math.pi / n
    
    for j in range(m):

        s = j * 2 * math.pi / m
        d = R + r * math.cos(s)
        vertices.append((d * math.cos(t), d * math.sin(t), r * math.sin(s)))
        # print(vertices[j])

faces = []
for i in range(n):
    
    for j in range(m):
        
        i2, j2 = (i + 1) % n, (j + 1) %  m
        faces.append((i * m + j, i2 * m + j, i2 * m + j2, i * m + j2))

with open("dadosToroAlto.off", "w") as f:
    f.write("OFF\n")
    f.write(f"{len(vertices)} {len(faces)} {2 * len(faces)}\n")

    for x, y, z in vertices:
        f.write(f"{x:.6f} {y:.6f} {z:.6f}\n")

    for a, b, c, d in faces:
        f.write(f"4 {a} {b} {c} {d} {random.randint(0, 1)} {random.randint(0, 1)} {random.randint(0, 1)}\n")