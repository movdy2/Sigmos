# Formula sheet — Math 105

Every formula the workbench can solve, in teaching order. Each entry names the symbols it needs, the value the worked example starts from, and the forms it can be solved for.

## Descriptive

### Standard error of the mean
How far a sample mean is expected to sit from the population mean.

    SE = s/sqrt(n)

    s = SE*sqrt(n)

    n = (s/SE)^2

- `SE` — standard error (score), e.g. 1.6087
- `s` — sample standard deviation (score), e.g. 9.6522
- `n` — sample size (count), e.g. 36

### Cohen's d (one sample)
Effect size in standard-deviation units; 0.2 small, 0.5 medium, 0.8 large.

    d = (xbar - mu0)/s

    xbar = mu0 + d*s

    mu0 = xbar - d*s

    s = (xbar - mu0)/d

- `d` — Cohen's d, e.g. 0.457583
- `xbar` — sample mean (score), e.g. 82.4166667
- `mu0` — reference mean (score), e.g. 78
- `s` — sample SD (score), e.g. 9.6521648

### Sample mean
The arithmetic centre: the total divided by the count.

    xbar = sumx/n

    sumx = xbar*n

    n = sumx/xbar

- `xbar` — sample mean (score), e.g. 82.4166667
- `sumx` — sum of the observations (score), e.g. 2967
- `n` — sample size (count), e.g. 36

### Coefficient of variation
Relative spread in percent, so samples with different units compare.

    cv = s/xbar*100

    s = cv*xbar/100

    xbar = s*100/cv

- `cv` — coefficient of variation (%), e.g. 11.711
- `s` — sample SD (score), e.g. 9.6521648
- `xbar` — sample mean (score), e.g. 82.4166667

## Inference

### One-sample Z statistic
Used when the population standard deviation sigma is known.

    z = (xbar - mu0)/(sigma/sqrt(n))

    xbar = mu0 + z*sigma/sqrt(n)

    mu0 = xbar - z*sigma/sqrt(n)

    sigma = (xbar - mu0)*sqrt(n)/z

    n = ((z*sigma)/(xbar - mu0))^2

- `z` — Z statistic, e.g. 2.7454981
- `xbar` — sample mean (score), e.g. 82.4166667
- `mu0` — hypothesised mean (score), e.g. 78
- `sigma` — population SD (score), e.g. 9.6521648
- `n` — sample size (count), e.g. 36

### One-sample t statistic
Used when sigma is unknown and s estimates it; df = n - 1.

    t = (xbar - mu0)/(s/sqrt(n))

    xbar = mu0 + t*s/sqrt(n)

    mu0 = xbar - t*s/sqrt(n)

    s = (xbar - mu0)*sqrt(n)/t

    n = ((t*s)/(xbar - mu0))^2

- `t` — t statistic, e.g. 2.7454981
- `xbar` — sample mean (score), e.g. 82.4166667
- `mu0` — hypothesised mean (score), e.g. 78
- `s` — sample SD (score), e.g. 9.6521648
- `n` — sample size (count), e.g. 36

### Margin of error of a mean
Half-width of the confidence interval: critical value times the standard error.

    moe = crit*s/sqrt(n)

    crit = moe*sqrt(n)/s

    s = moe*sqrt(n)/crit

    n = (crit*s/moe)^2

- `moe` — margin of error (score), e.g. 3.2658227
- `crit` — critical value (z* or t*), e.g. 2.0301079
- `s` — standard deviation (score), e.g. 9.6521648
- `n` — sample size (count), e.g. 36

### Confidence interval for a mean
The interval is the sample mean plus or minus the margin of error.

    low = xbar - moe

    high = xbar + moe

    xbar = (low + high)/2

    moe = high - xbar

- `low` — lower bound (score), e.g. 79.1508439
- `high` — upper bound (score), e.g. 85.6824894
- `xbar` — sample mean (score), e.g. 82.4166667
- `moe` — margin of error (score), e.g. 3.2658227

### Sample size for a target margin
Rounds up in practice: you cannot take a fraction of an observation.

    n = (crit*sigma/moe)^2

    moe = crit*sigma/sqrt(n)

    sigma = moe*sqrt(n)/crit

- `n` — sample size (count), e.g. 36
- `crit` — critical value, e.g. 1.96
- `sigma` — standard deviation (score), e.g. 15
- `moe` — target margin (score), e.g. 4.9

### Variance of the sample mean
Averaging n observations divides the variance by n, not by sqrt(n).

    varxbar = sigma^2/n

    sigma = sqrt(varxbar*n)

    n = sigma^2/varxbar

- `varxbar` — variance of xbar, e.g. 2.587873016
- `sigma` — population SD (score), e.g. 9.6521648
- `n` — sample size (count), e.g. 36

### Correlation coefficient
Covariance scaled by the two standard deviations; between -1 and 1.

    rho = cov/(sigmax*sigmay)

    cov = rho*sigmax*sigmay

    sigmax = cov/(rho*sigmay)

- `rho` — correlation, e.g. 0.8
- `cov` — covariance, e.g. 4.8
- `sigmax` — SD of X, e.g. 2
- `sigmay` — SD of Y, e.g. 3

### Confidence interval half-width
The margin of error of xbar +/- z sigma / sqrt(n).

    E = z*sigma/sqrt(n)

    sigma = E*sqrt(n)/z

    n = (z*sigma/E)^2

    z = E*sqrt(n)/sigma

- `E` — margin of error (score), e.g. 3.153055
- `z` — critical value, e.g. 1.96
- `sigma` — population SD (score), e.g. 9.6521648
- `n` — sample size (count), e.g. 36

## Distributions

### Standardise a normal observation
Turns any normal variable into the standard normal Z.

    z = (x - mu)/sigma

    x = mu + z*sigma

    mu = x - z*sigma

    sigma = (x - mu)/z

- `z` — standard score, e.g. 1
- `x` — observation (score), e.g. 115
- `mu` — mean (score), e.g. 100
- `sigma` — standard deviation (score), e.g. 15

### Binomial mean
For X ~ B(n, p) the expected number of successes is n p.

    mu = n*p

    n = mu/p

    p = mu/n

- `mu` — expected successes (count), e.g. 5
- `n` — number of trials (count), e.g. 10
- `p` — success probability, e.g. 0.5

### Binomial standard deviation
The variance of X ~ B(n, p) is n p (1 - p).

    sd = sqrt(n*p*(1 - p))

- `sd` — standard deviation (count), e.g. 1.5811388
- `n` — number of trials (count), e.g. 10
- `p` — success probability, e.g. 0.5

### Poisson mean and variance
For X ~ Poisson(lambda) the mean and the variance both equal lambda.

    lambda = mu

    mu = lambda

- `lambda` — rate (count), e.g. 3
- `mu` — mean (count), e.g. 3

### Binomial variance
n p (1 - p); the spread is widest at p = 0.5.

    var = n*p*(1 - p)

    n = var/(p*(1 - p))

- `var` — variance, e.g. 9
- `n` — trials (count), e.g. 36
- `p` — success probability, e.g. 0.5

### Uniform mean
The midpoint of the interval.

    mu = (a + b)/2

    a = 2*mu - b

    b = 2*mu - a

- `mu` — mean, e.g. 5
- `a` — lower bound, e.g. 0
- `b` — upper bound, e.g. 10

### Exponential CDF
P(X <= x) for the exponential with mean theta.

    F = 1 - exp(-x/theta)

    x = -theta*ln(1 - F)

    theta = -x/ln(1 - F)

- `F` — P(X <= x), e.g. 0.3934693
- `x` — query point, e.g. 1
- `theta` — mean theta, e.g. 2

## Probability

### Addition rule
Subtract the overlap once; only for two events.

    union = pa + pb - both

    pa = union + both - pb

    pb = union + both - pa

    both = pa + pb - union

- `union` — P(A or B), e.g. 0.7
- `pa` — P(A), e.g. 0.5
- `pb` — P(B), e.g. 0.4
- `both` — P(A and B), e.g. 0.2

### Conditional probability
The sample space shrinks to B, so divide by P(B).

    given = both/pb

    both = given*pb

    pb = both/given

- `given` — P(A | B), e.g. 0.4
- `both` — P(A and B), e.g. 0.2
- `pb` — P(B), e.g. 0.5

### Total probability (two groups)
Weight each conditional by the group's own probability.

    pa = a1*pb1 + a2*pb2

    a1 = (pa - a2*pb2)/pb1

    a2 = (pa - a1*pb1)/pb2

    pb1 = (pa - a2*pb2)/a1

    pb2 = (pa - a1*pb1)/a2

- `pa` — P(A), e.g. 0.38
- `a1` — P(A | B1), e.g. 0.2
- `pb1` — P(B1), e.g. 0.3
- `a2` — P(A | B2), e.g. 0.4571428571
- `pb2` — P(B2), e.g. 0.7

### Bayes' rule
Posterior = likelihood x prior / evidence, with the evidence from the total-probability rule.

    post = like*prior/evidence

    like = post*evidence/prior

    prior = post*evidence/like

    evidence = like*prior/post

- `post` — P(B | A), e.g. 0.5601503759
- `like` — P(A | B), e.g. 0.2
- `prior` — P(B), e.g. 0.3
- `evidence` — P(A), e.g. 0.1071428571

### Probability over an interval
For a continuous variable the endpoints carry no probability, so < and <= agree.

    p = fb - fa

    fb = p + fa

    fa = fb - p

- `p` — P(a < X < b), e.g. 0.2417303371
- `fb` — F(b), e.g. 0.8413447461
- `fa` — F(a), e.g. 0.599614409

### Variance from the second moment
E(X^2) is not the variance: subtract the square of the mean.

    var = ex2 - mu^2

    ex2 = var + mu^2

    mu = sqrt(ex2 - var)

- `var` — variance, e.g. 4
- `ex2` — E(X^2), e.g. 13
- `mu` — mean, e.g. 3

### Complement rule
The chance an event does not happen is one minus the chance it does.

    pA = 1 - pNotA

    pNotA = 1 - pA

- `pA` — P(A), e.g. 0.35
- `pNotA` — P(not A), e.g. 0.65

### Bayes' theorem (two cases)
Reverses a conditional through the law of total probability, in two branches.

    pBgivenA = (pAgivenB*pB)/(pAgivenB*pB + pAgivenNotB*pNotB)

- `pBgivenA` — P(B | A), e.g. 0.2686567
- `pAgivenB` — P(A | B), e.g. 0.9
- `pB` — P(B), e.g. 0.02
- `pAgivenNotB` — P(A | not B), e.g. 0.05
- `pNotB` — P(not B), e.g. 0.98

## Regression

### Least-squares line
The line passes through the point of means.

    b0 = ybar - b1*xbar

    b1 = sxy/sxx

    sxy = b1*sxx

    sxx = sxy/b1

    ybar = b0 + b1*xbar

    xbar = (ybar - b0)/b1

- `b1` — slope, e.g. 2.017142857
- `sxy` — S_xy (score), e.g. 33.7
- `sxx` — S_xx (score), e.g. 16.7069
- `b0` — intercept, e.g. 0.0066666667
- `ybar` — mean of y (score), e.g. 7.066666667
- `xbar` — mean of x (score), e.g. 3.5
