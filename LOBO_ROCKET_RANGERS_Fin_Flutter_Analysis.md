# Fin Flutter Analysis: LOBO ROCKET RANGERS

## 1. Results (`Simulation 8` — AeroTech `M1600R`)

**Conclusion:** The fins are not expected to flutter on the `M1600R`.
- **Max Flight Velocity ($V_{\max}$):** `900 ft/s` (`274.204 m/s`, **Mach 0.820**) at `t = 4.276 s`
- **Predicted Flutter Velocity ($V_f$):** `1,327 to 1,534 ft/s` (**Mach 1.21 to 1.40**), depending on G10 shear modulus ($G$)

| G10 Shear Modulus $G$ | Flutter Velocity $V_f$ | Flutter Mach | Safety Factor ($V_f / V_{\max}$) | Margin Above $V_{\max}$ | Status (vs. 1.5 Rule of Thumb) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **380,000 psi (2.6 GPa)** | 1,327 ft/s (1,327.6 exact) | 1.21 | **1.47** (1.476 exact) | +47% | **Borderline** (just under 1.5) |
| **425,000 psi (2.9 GPa)** | 1,404 ft/s (1,404.0 exact) | 1.28 | **1.56** (1.561 exact) | +56% | **Pass** |
| **507,600 psi (3.5 GPa)** | 1,534 ft/s (1,534.4 exact) | 1.40 | **1.70** (1.706 exact) | +70% | **Pass** |

> 6 other motors in the OpenRocket file—including the higher-thrust **`M2500T`** and **`M1845NT`**—have no saved simulation data and were not analyzed.

---

## 2. Proof & Calculations

### 2.1 Fin Geometry (`<freeformfinset>` in `rocket.ork`)
- **Fin Count / Material / Section:** 4 fins, `Fiberglass, G10, bulk` (`1800 kg/m³`), `airfoil` cross-section, thickness $t = 0.00635\text{ m} = 0.2500\text{ in}$
- **Root Tab (excluded from exposed area):** height `1.2500 in`, length `11.0000 in`, `filletradius = 0.0`
- **Exposed Fin Outline:** $(0.0,\ 0.0),\ (5.0,\ 6.0),\ (9.0,\ 6.5),\ (12.0,\ 0.0)\text{ in}$
- **Dimensions:** Root chord $c_r = 12.0\text{ in}$, Tip chord $c_t = 4.0\text{ in}$ (sloped edge $4.0311\text{ in}$), Span $b = 6.50\text{ in}$
- **Actual Fin Area ($S$, Shoelace Formula):**
  $$S = \frac{1}{2} \left| (0 \cdot 6 - 5 \cdot 0) + (5 \cdot 6.5 - 9 \cdot 6) + (9 \cdot 0 - 12 \cdot 6.5) + (12 \cdot 0 - 0 \cdot 0) \right| = \frac{99.5}{2} = \mathbf{49.7500\text{ in}^2}$$
- **Dimensionless Ratios:**
  - $AR = \frac{b^2}{S} = \frac{6.50^2}{49.75} = \mathbf{0.8492}$
  - $\lambda = \frac{c_t}{c_r} = \frac{4.0}{12.0} = \mathbf{0.3333}$
  - $\frac{t}{c_r} = \frac{0.25}{12.0} = \mathbf{0.020833}, \qquad \left(\frac{t}{c_r}\right)^3 = \mathbf{9.0422 \times 10^{-6}}$

### 2.2 Flight Condition at Peak Velocity (`Simulation 8`, 1,018 datapoints)
- **Launch Site / Apogee:** `890.0 m` (`2,920 ft`) MSL / `2,956.4 m` (`9,700 ft`) AGL
- **Peak Velocity (`t = 4.2760 s`):**
  - Altitude: `619.57 m` (`2,032.7 ft` AGL) / `1,509.57 m` (`4,952.7 ft` MSL)
  - $V_{\max} = 274.204\text{ m/s} = \mathbf{899.62\text{ ft/s}}$ (**Mach 0.8200**)
  - Air pressure: $P = 84{,}460\text{ Pa} = \mathbf{12.2499\text{ psi}}$
  - Air temperature: $278.34\text{ K}$ ($5.19^\circ\text{C}$)
  - Speed of sound: $a = 334.44\text{ m/s} = \mathbf{1{,}097.25\text{ ft/s}}$

### 2.3 NACA TN 4197 / Apogee Peak of Flight #291 Formula
$$V_f = a \sqrt{\frac{G}{D}}, \qquad D = \frac{1.337 \cdot AR^3 \cdot P \cdot (\lambda + 1)}{2 \cdot (AR + 2) \cdot (t/c_r)^3}$$

- **Denominator $D$:**
  $$D = \frac{1.337 \cdot (0.849246)^3 \cdot 12.2499 \cdot (0.333333 + 1)}{2 \cdot (0.849246 + 2) \cdot 9.042245 \times 10^{-6}} = \frac{13.3752}{5.1527 \times 10^{-5}} = \mathbf{259{,}577}$$
- **$G = 380{,}000\text{ psi}$:** $V_f = 1{,}097.25 \sqrt{380{,}000 / 259{,}577} = \mathbf{1{,}327.6\text{ ft/s}}$ ($\text{Mach } 1.210$, $\text{SF} = \mathbf{1.476}$)
- **$G = 425{,}000\text{ psi}$:** $V_f = 1{,}097.25 \sqrt{425{,}000 / 259{,}577} = \mathbf{1{,}404.0\text{ ft/s}}$ ($\text{Mach } 1.280$, $\text{SF} = \mathbf{1.561}$)
- **$G = 507{,}600\text{ psi}$:** $V_f = 1{,}097.25 \sqrt{507{,}600 / 259{,}577} = \mathbf{1{,}534.4\text{ ft/s}}$ ($\text{Mach } 1.398$, $\text{SF} = \mathbf{1.706}$)

### 2.4 Full-Flight Timestep Check (All 1,018 Datapoints, $G = 380{,}000\text{ psi}$)
- **Worst-case timestep:** `t = 4.2320 s` (`607.70 m` / `1,993.8 ft` AGL), $V = 899.43\text{ ft/s}$, $P = 12.2673\text{ psi}$, $a = 1{,}097.40\text{ ft/s}$
- **Minimum $V_f = 1{,}326.8\text{ ft/s}$, Minimum $\text{SF} = 1.4752$ (+47.52% margin)**

---

## 3. Corrections From Earlier PDF

The earlier PDF used the simple trapezoid formula $(12 + 4)/2 \times 6.5 = 52.0\text{ in}^2$, overpredicting $V_f$ by ~83–87 ft/s:

| Metric | Earlier PDF | Corrected PDF |
| :--- | :--- | :--- |
| **Fin area $S$** | 52.0 in² | **49.8 in²** (49.75 in² exact) |
| **Aspect ratio $AR$** | 0.812 | **0.849** |
| **$V_f$ at 380k / 425k psi** | 1,410 / 1,491 ft/s | **1,327 / 1,404 ft/s** |
| **Flutter Mach (380k / 425k)** | 1.28 / 1.36 | **1.21 / 1.28** |
| **Margin above $V_{\max}$** | +57% / +66% | **+47% / +56%** |
| **Additional $G$ checked** | — | **507,600 psi (3.5 GPa)** → 1,534 ft/s (+70%) |

---

## 4. Comments, Questions & Concerns

1. **6 of 7 motors have no saved flight data:** File contains `M1075DM`, `M1600R` (×2), `M1297W`, `M1350W`, `M750W`, `M2500T`, and `M1845NT`, but only `M1600R` (`Simulation 8`) is simulated. `M2500T` and `M1845NT` will fly faster and reduce flutter margin. *Question: Which motor is the competition configuration?*
2. **Low-end G10 modulus (`380,000 psi`) is below SF 1.5:** $\text{SF} = 1.475$ is just under the 1.5 rule of thumb, and OpenRocket does not store $G$. *Question: What G10 shear modulus $G$ and minimum safety factor are required?*
3. **Simulation staleness:** `Simulation 8` is from `10 Dec 2026`; re-run if mass or fin geometry changed afterward.
4. **Fin tabs & fillets not modeled:** `1.25 in × 11.0 in` root tab and fillets (`filletradius = 0.0` in file) are excluded from NACA TN 4197, which assumes a rigid cantilevered root.
5. **Transonic / screening limitation:** At **Mach 0.82**, compressibility effects matter; NACA TN 4197 is a design-stage screening estimate, not a substitute for ground stiffness testing or flight qualification.
