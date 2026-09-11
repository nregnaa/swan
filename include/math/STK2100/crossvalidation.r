cost <- read.table("nuclear.dat", header=TRUE)
lm_fit <- lm(log(cost)~date+t1+t2+cap+pr+ne+ct+bw+cum.n+pt,data=cost)

library(leaps)

predict.regsubsets <- function(object, newdata, id, ...) {
  form <- as.formula(object$call[[2]])
  mat <- model.matrix(form, newdata)
  coefi <- coef(object, id = id)
  xvars <- names(coefi)
  mat[, xvars] %*% coefi
}

set.seed(20200219)
N <- nrow(cost)
K <- 10

index <- sample(rep(1:K, ceiling(N/K))[1:N])
err_kcv <- rep(0, 10)

for(k in 1:K){
	train_data <- cost[index != k,]
	test_data <- cost[index == k,]

	best_fit <- regsubsets(log(cost)~date+t1+t2+cap+pr+ne+ct+bw+cum.n+pt,nvmax = 10, data=train_data)

	for(p in 1:10){
		predi <- predict.regsubsets(best_fit, test_data, id = p)

		fold_error <- sum((log(test_data$cost) - predi)^2)
		err_kcv[p] <- err_kcv[p] + (fold_error / N)
	}
}

which.min(err_kcv)
plot(err_kcv, type = "b", xlab = "Covariates count", ylab
= "CV MSE", pch = 19, col = "blue")
