# ورقة القوانين والمعادلات الشاملة — Math 105 (المحاضرات 1–7)

A single sheet for the seven lectures: what to compute, with the symbol the app uses. Written as
plain Unicode mathematics so it prints, pastes into Word and survives a copy into the notes page;
`docs/FORMULAS.md` remains the map from these formulas to the code that evaluates them.

## 1. الإحصاء الوصفي · Descriptive statistics (Lec 1)

| Quantity | Formula |
| --- | --- |
| الوسط الحسابي للعينة · Sample mean | x̄ = Σxᵢ / n |
| التباين للعينة · Sample variance | s² = Σ(xᵢ − x̄)² / (n − 1) |
| الانحراف المعياري · Standard deviation | s = √s² |
| المدى الربيعي · Interquartile range | IQR = f_s = Q₃ − Q₁ |
| معامل الاختلاف · Coefficient of variation | CV = (s / x̄) × 100 % |

## 2. الاحتمالات والأحداث · Probability (Lec 2)

| Rule | Formula |
| --- | --- |
| الاحتمال الكلاسيكي · Classical | P(A) = n(A) / N |
| الحدث المكمّل · Complement | P(Ā) = 1 − P(A) |
| الاتحاد · Addition | P(A ∪ B) = P(A) + P(B) − P(A ∩ B) |
| الشرطية والضرب · Conditional / multiplication | P(A ∣ B) = P(A ∩ B) / P(B), so P(A ∩ B) = P(A ∣ B)·P(B) |
| الاحتمال الكلي · Total probability | P(A) = Σ P(A ∣ Bᵢ)·P(Bᵢ) |
| بايز · Bayes | P(Bᵣ ∣ A) = P(A ∣ Bᵣ)P(Bᵣ) / Σ P(A ∣ Bᵢ)P(Bᵢ) |
| الاستقلال · Independence | A ⊥ B ⟺ P(A ∩ B) = P(A)·P(B) ⟺ P(A ∣ B) = P(A) |

## 3. المتغيرات العشوائية · Random variables (Lec 3)

| Quantity | Formula |
| --- | --- |
| PMF (discrete) | Σ f(xᵢ) = 1 |
| PDF (continuous) | ∫ f(x) dx = 1, and P(a ≤ X ≤ b) = ∫ₐᵇ f(x) dx |
| CDF | F(x) = P(X ≤ x) = Σ_{xᵢ ≤ x} f(xᵢ) or ∫_{−∞}^{x} f(t) dt |
| التوقع · Expectation | μ = E(X) = Σ xᵢ f(xᵢ) or ∫ x f(x) dx |
| التباين · Variance | σ² = E(X²) − [E(X)]² |
| الخطية · Linearity | E(aX + b) = a·E(X) + b, Var(aX + b) = a²·Var(X) |

## 4. التوزيعات الخاصة · Special distributions (Lec 4)

| Distribution | Formula | Mean, variance |
| --- | --- | --- |
| ذو الحدين · Binomial b(n, p) | f(x) = C(n, x) pˣ (1 − p)^{n−x} | μ = np, σ² = np(1 − p) |
| الهيبيرجيومتري · Hypergeometric HYP(n, N, M) | f(x) = C(M, x)·C(N − M, n − x) / C(N, n) | from the distribution |
| بواسون · Poisson POIS(λ) | f(x) = e^{−λ} λˣ / x! | μ = σ² = λ |
| المنتظم · Uniform U(α, β) | f(x) = 1 / (β − α) | μ = (α + β)/2, σ² = (β − α)²/12 |
| الأسي · Exponential EXP(θ) | f(x) = (1/θ) e^{−x/θ}, F(x) = 1 − e^{−x/θ} | μ = θ, σ² = θ² |
| الطبيعي المعياري · Standard normal | Z = (X − μ)/σ ~ N(0, 1), Φ(−z) = 1 − Φ(z) | μ = 0, σ² = 1 |

Two consequences worth memorising: the Poisson approximation to the binomial when n ≥ 20 and
p ≤ 0.05 gives λ = np; and the exponential has no memory,
P(X > T + t ∣ X > T) = P(X > t) = e^{−t/θ}.

## 5. التوزيعات المشتركة · Bivariate distributions (Lec 5)

| Quantity | Formula |
| --- | --- |
| الهامشية · Marginal | g_X(x) = Σ_y h(x, y) or ∫ f(x, y) dy |
| الاستقلال · Independence | h(x, y) = g_X(x)·g_Y(y), or f(x, y) = f_X(x)·f_Y(y) |
| التباين المشترك · Covariance | σ_xy = cov(X, Y) = E[XY] − μ_X μ_Y |
| الارتباط · Correlation | ρ_xy = cov(X, Y) / (σ_X σ_Y), with −1 ≤ ρ_xy ≤ 1 |
| التراكيب الخطية · Linear combinations | Var(Σ aᵢXᵢ) = Σ aᵢ² Var(Xᵢ) + 2 Σ_{i<j} aᵢaⱼ cov(Xᵢ, Xⱼ) |

## 6. المعاينة والتقدير · Sampling and estimation (Lec 6)

| Quantity | Formula |
| --- | --- |
| توزيع الوسط · Sampling distribution of x̄ | μ_x̄ = μ, σ_x̄ = σ/√n |
| النهاية المركزية · CLT | n ≥ 30 ⟹ Z = (x̄ − μ)/(σ/√n) ~ N(0, 1) |
| توزيع t · Student t | T = (x̄ − μ)/(S/√n) ~ t with ν = n − 1 |
| النسبة · Sample proportion p̂ = X/n | μ_p̂ = P, σ_p̂ = √(P(1 − P)/n), Z = (p̂ − P)/√(P(1 − P)/n) |
| فترة ثقة للوسط (σ معلوم، أو n كبير) | x̄ ± z_{α/2}·σ/√n |
| فترة ثقة للوسط (σ مجهول، n < 30) | x̄ ± t_{α/2, n−1}·S/√n |
| فترة ثقة للنسبة | p̂ ± z_{α/2}·√(p̂(1 − p̂)/n) |
| حجم العينة · Sample size for a margin E | n = (σ·z_{α/2} / E)² |

## 7. اختبارات الفرضيات · Tests of hypotheses (Lec 7)

| Test | Statistic |
| --- | --- |
| وسط واحد · One mean (σ known / unknown) | Z_c = (x̄ − μ₀)/(σ/√n), or T_c = (x̄ − μ₀)/(S/√n), ν = n − 1 |
| الفرق بين وسطين (σ معلومة) · Two means | Z_c = ((x̄₁ − x̄₂) − d₀) / √(σ₁²/n₁ + σ₂²/n₂) |
| الفرق بين وسطين (مجمّع) · Pooled t | T_c = ((x̄₁ − x̄₂) − d₀) / (S_p·√(1/n₁ + 1/n₂)), S_p² = ((n₁ − 1)S₁² + (n₂ − 1)S₂²)/(n₁ + n₂ − 2), ν = n₁ + n₂ − 2 |
| العينات المزدوجة · Paired, dᵢ = xᵢ − yᵢ | T_c = (d̄ − d₀)/(S_d/√n), ν = n − 1 |
| النسبة · One proportion | Z_c = (p̂ − p₀)/√(p₀(1 − p₀)/n) |
| الفرق بين نسبتين · Two proportions | Z_c = (p̂₁ − p̂₂)/√(p̂(1 − p̂)(1/n₁ + 1/n₂)), p̂ = (X₁ + X₂)/(n₁ + n₂) |

**قاعدة القرار · Decision rule.** Reject H₀ when the P-value is at most α, or equivalently when the
statistic falls past the critical value on the side the alternative points to.

---

What the workbench already computes from this sheet: the calculator pages evaluate every formula
above, `docs/FORMULAS.md` names the code that does it, and the *Tables* tab holds the critical values
of z, t, χ² and F.

سُبْحَانَ اللهِ وَبِحَمْدِهِ، سُبْحَانَ اللهِ العَظِيمُ
