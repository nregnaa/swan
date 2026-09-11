cost <- read.table("nuclear.dat", header=TRUE)
library(glmnet)

x <- model.matrix(log(cost) ~ date+t1+t2+cap+pr+ne+ct+bw+cum.n+pt, cost)[,-1]
y <- log(cost$cost)

set.seed(123)
lasso <- cv.glmnet(x, y, alpha=1, nfolds=10)

plot(lasso)

min(lasso$cvm)
lasso$lambda.min
