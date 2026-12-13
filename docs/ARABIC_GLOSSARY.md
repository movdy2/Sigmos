# المصطلحات العربية — Arabic glossary

Sigmos ships an Arabic interface, so the same English term has to read the same way on every
screen. This file is the authority for that, and `tools/check_translations.lua` enforces two of its
rules on every run:

1. **Terms.** When an English label in `src/core/Localization.cpp` is exactly one of the terms
   below, its Arabic must contain the Arabic given here.
2. **Rejected variants.** The Arabic in the second table must not appear anywhere in the catalogue.
   They are spellings and loan-translations that were used once and then replaced, and they creep
   back in through copy-and-paste.

A third rule is checked too: a term that no label uses is a claim about the interface that the
interface cannot keep, so it fails as well.

The table is deliberately short. Only terms that actually recur in the interface belong here —
adding the whole vocabulary of the textbook would make the check noisy and the file unreadable.
Equations, symbols and course codes stay as they are in both languages (`μ₀`, `x̄`, `σ`, `MATH 105`).

## Terms

| English | Arabic | Note |
| --- | --- | --- |
| Mean | المتوسط | not المعدل |
| Variance | التباين | |
| Standard deviation | الانحراف المعياري | |
| Standard error | الخطأ المعياري | |
| Confidence interval | فترة الثقة | not مجال الثقة |
| Confidence level | مستوى الثقة | |
| Significance level | مستوى الدلالة | not مستوى المعنوية |
| Null hypothesis | الفرضية الصفرية | |
| Alternative hypothesis | الفرضية البديلة | |
| Hypothesis test | اختبار الفرضيات | |
| p-value | القيمة الاحتمالية | not القيمة الاحتمالية المعنوية |
| Sample | العيّنة | shadda on the yāʼ |
| Sample size | حجم العيّنة | |
| Proportion | النسبة | |
| Margin of error | هامش الخطأ | |
| Chi-square | كاي تربيع | not مربع كاي |
| Distribution | التوزيع | |
| Sampling distribution | توزيع المعاينة | |
| Probability | الاحتمال | |
| Regression | الانحدار | |
| Residual | البواقي | plural, as the table is a list |
| Critical value | الحرج | the screens show `CRITICAL` and `الحد الحرج` |
| Degrees of freedom | درجات الحرية | |
| Formula | الصيغة | |
| Chapter | الفصل | |
| Screen | الشاشة | the design preview's one caption |
| Design preview | معاينة التصميم | the dialog that shows the Figma screens |

## Rejected variants

| Do not write | Write instead | Why |
| --- | --- | --- |
| مربع كاي | كاي تربيع | the χ² name is written in one order only |
| العينة | العيّنة | the shadda is part of the spelling, not decoration |
| عينتان | عيّنتان | same, in the dual |
| مستوى المعنوية | مستوى الدلالة | one term for α |
