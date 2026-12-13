import csv
import numpy as np
import matplotlib.pyplot as plt

times, rolls, pitches = [], [], []
with open("equilibrium_trace.csv", "r") as f:
    reader = csv.DictReader(f)
    for row in reader:
        times.append(float(row["time"]))
        rolls.append(float(row["roll_rad"]))
        pitches.append(float(row["pitch_rad"]))

fig = plt.figure(figsize=(10, 6))
ax = fig.add_subplot(111, projection="3d")

L = 1.0
x = L * np.cos(rolls)
y = -L * np.sin(rolls)
z = L * np.sin(pitches)

ax.plot(x, y, z, color="#1f77b4", linewidth=2, label="Tip Trajectory")
ax.scatter([x[0]], [y[0]], [z[0]], color="red", s=60, label="Start (Imbalance)")
ax.scatter([x[-1]], [y[-1]], [z[-1]], color="green", s=80, label="Equilibrium State")

ax.set_title("Equilibrium 3D: Balance Beam Stabilization Trajectory")
ax.set_xlabel("X (Beam Axis)")
ax.set_ylabel("Y (Gravity Axis)")
ax.set_zlabel("Z (Lateral Pitch)")
ax.legend()
plt.tight_layout()
plt.savefig("equilibrium_3d.png", dpi=150)
print("Saved 3D plot to equilibrium_3d.png")
