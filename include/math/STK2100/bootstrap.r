cost <- read.table("nuclear.dat", header=TRUE)
library(leaps)

predict.regsubsets <- function(object, newdata, id, ...) {
  form <- as.formula(object$call[[2]])
  mat <- model.matrix(form, newdata)
  coefi <- coef(object, id = id)
  xvars <- names(coefi)
  mat[, xvars] %*% coefi
}

B <- 1000
N <- nrow(cost)
set.seed(123)

err_train_all <- rep(0, 10)
full_fit <- regsubsets(log(cost)~date+t1+t2+cap+pr+ne+ct+bw+cum.n+pt,nvmax = 10,data = cost)
for(i in 1:10){
	predi_train <- predict.regsubsets(full_fit, cost, id = i)
	err_train_all[i] <- mean((log(cost$cost) - predi_train)^2)
}

err_boot <- rep(0, 10)
n_test <- rep(0, 10)

for(b in 1:B){
	index <- sample(N, replace = TRUE)
	training <- cost[index, ]
	test <- cost[-unique(index), ]
	
	if(nrow(test) == 0) next

	boot_fit <- regsubsets(log(cost)~date+t1+t2+cap+pr+ne+ct+bw+cum.n+pt,nvmax = 10,data = training)

	models_found <- nrow(summary(boot_fit)$which)

	for(p in 1:models_found){
		predi <- predict.regsubsets(boot_fit, test, id = p)

		err_boot[p] <- err_boot[p] + sum((log(test$cost) - predi)^2)
		n_test[p] <- n_test[p] + nrow(test)
	}
}

err_boot_1 <- err_boot / n_test
err_boot_632 <- 0.368*err_train_all+0.632*err_boot_1

min_boot_1 <- which.min(err_boot_1)
min_boot_632 <- which.min(err_boot_632)

plot(1:10, err_boot_1, type = "b", xlab = "Model Complexity (Variables)", 
     col = 2, pch = 16, ylab = "Error", main = "0.632 Bootstrap Estimate",
     ylim = c(min(err_boot_632), max(err_boot_1)))
lines(1:10, err_boot_632, type = "b", pch = 18, col = 4, lwd = 2)
abline(v = min_boot_1, lty = 3, col = 2)
abline(v = min_boot_632, lty = 3, col = 4)
legend("topright", legend = c("Err_boot(1)", "Err_boot(0.632)"), 
       pch = c(16, 18), col = c(2, 4))

print(paste("Optimal model size via 0.632 estimator:", min_boot_632))
