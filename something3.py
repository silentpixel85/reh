# ==============================
# PROGRAM 1: LINEAR REGRESSION
# ==============================

import matplotlib.pyplot as plt

x= [1, 2, 3, 4, 5, 6, 7, 8, 9, 10]
y= [3, 4, 5, 7, 8, 9, 11, 12, 13, 15]

n= len(x)

#Find mean of x and y
x_mean = sum(x) / n
y_mean = sum(y) / n

# Calculate slope
numerator = 0
denominator = 0

for i in range(n):
   numerator += (x[i] - x_mean) * (y[i] - y_mean)
   denominator += (x[i] - x_mean) ** 2

m = numerator / denominator
b = y_mean - m * x_mean

# Predict y values
y_pred = []

for value in x:
   y_pred.append(m * value + b)

# Calculate mean squared error
mse = 0
for i in range(n):
   mse += (y[i] - y_pred[i]) ** 2

mse = mse / n

print("Slope:", round(m, 2))
print("Intercept:", round(b, 2))
print("Mean Squared Error:", round(mse, 4))
print("Predicted values:", [round(value, 2) for value in y_pred])

# Plot actual points and regression line
plt.scatter(x, y, label="Actual Data")
plt.plot(x, y_pred, label="Regression Line")
plt.xlabel("X")
plt.ylabel("Y")
plt.title("Linear Regression From Scratch")
plt.legend()
plt.show()


# ==============================
# PROGRAM 2: NAIVE BAYES
# ==============================

data = [
  ["Sunny", "Hot", "High", False, "No"],
  ["Sunny", "Hot", "High", True, "No"],
  ["Overcast", "Hot", "High", False, "Yes"],
  ["Rain", "Mild", "High", False, "Yes"],
  ["Rain", "Cool", "Normal", False, "Yes"],
  ["Rain", "Cool", "Normal", True, "No"],
  ["Overcast", "Cool", "Normal", True, "Yes"],
  ["Sunny", "Mild", "High", False, "No"],
  ["Sunny", "Cool", "Normal", False, "Yes"],
  ["Rain", "Mild", "Normal", False, "Yes"],
  ["Sunny", "Mild", "Normal", True, "Yes"],
  ["Overcast", "Mild", "High", True, "Yes"],
  ["Overcast", "Hot", "Normal", False, "Yes"],
  ["Rain", "Mild", "High", True, "No"]
]

test = ["Sunny", "Cool", "High", True]

# Find all classes
classes = []
for row in data:
   if row[-1] not in classes:
       classes.append(row[-1])

probabilities = {}

for c in classes:
   class_rows=[rowforrowindataifrow[-1]== c]
   prior = len(class_rows) / len(data)

    probability = prior

    # Calculate probability for each feature
    for i in range(len(test)):
       count = 0
       for row in class_rows:
           if row[i] == test[i]:
               count += 1
      probability *= count / len(class_rows)

  probabilities[c] = probability

print("Class probabilities:")

forcin probabilities:
   print(c, ":", round(probabilities[c], 6))

prediction = max(probabilities, key=probabilities.get)

print("Predicted class:", prediction)


# ==============================
# PROGRAM 3: PLOTTING A HISTOGRAM
# ==============================

import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

marks = [45, 52, 67, 71, 55, 48, 62, 73, 81, 59,
     66, 74, 88, 91, 53, 69, 77, 84, 61, 58,
     72, 65, 49, 56, 63, 78, 86, 92, 70, 68]

marks = np.array(marks)

bins = [40, 50, 60, 70, 80, 90, 100]
labels = ["40-49", "50-59", "60-69", "70-79", "80-89", "90-99"]

# Find number of students in each interval
frequency = pd.cut(marks, bins=bins, right=False, labels=labels).value_counts().sort_index()

print("Class frequencies:")
print(frequency)

print()
print("Maximum students:", frequency.idxmax())
print("Minimum students:", frequency.idxmin())
print("The distribution is approximately symmetric with a slight left skew.")

# Plot the histogram
plt.hist(marks, bins=bins, edgecolor="black")
plt.xlabel("Marks")
plt.ylabel("Number of Students")
plt.title("Distribution of Students' Examination Marks")
plt.xticks(bins)
plt.grid(axis="y", alpha=0.3)
plt.show()


# ==============================
# PROGRAM 4: INTERPRETING SHAPE AND SKEWNESS
# ==============================

import numpy as np
import matplotlib.pyplot as plt

scores= [32, 38, 41, 45, 47, 49, 51, 52, 53, 54,
      55, 56, 57, 58, 59, 60, 61, 62, 63, 64,
      65, 66, 67, 68, 69, 70, 71, 72, 73, 74,
      75, 76, 77, 78, 79, 81, 84, 88, 92, 97]

bins=[30, 40, 50, 60, 70, 80, 90, 100]

#Find the number of students in each interval
frequency, edges = np.histogram(scores, bins=bins)

print("Class frequencies:")

foriin range(len(frequency)):
  print(f"{bins[i]}-{bins[i+1]-1}: {frequency[i]}")

print()

print("Mean:", round(np.mean(scores), 2))

print("Median:", np.median(scores))

print("Shape: Approximately symmetric")

print("Skewness: The distribution is approximately symmetric.")

print("Gaps/Unusual observations: There are no major gaps.")

print("The scores 32 and 97 are at the ends of the distribution but are not extreme outliers.")

#Plot the histogram
plt.hist(scores, bins=bins, edgecolor="black")

plt.xlabel("Marks")

plt.ylabel("Number of Students")

plt.title("Distribution of Examination Scores")

plt.grid(axis="y", alpha=0.3)

plt.show()


# ==============================
# PROGRAM 5: HISTOGRAM VS. BAR CHART
# ==============================

import matplotlib.pyplot as plt

#Dataset A
ages = [21, 22, 23, 24, 25, 26, 27, 28, 29, 30,
     31, 32, 33, 34, 35, 36, 37, 38, 39, 40,
     41, 42, 43, 44, 45]

#Dataset B
departments = ["CSE", "ECE", "ME", "CE", "EE"]
students = [120, 90, 75, 65, 80]

#Histogram for Dataset A
plt.hist(ages, bins=[20, 25, 30, 35, 40, 45, 46], edgecolor="black")
plt.xlabel("Age")
plt.ylabel("Number of Employees")
plt.title("Age Distribution of Employees")
plt.grid(axis="y", alpha=0.3)
plt.show()

#Bar chart for Dataset B
plt.bar(departments, students, edgecolor="black")
plt.xlabel("Department")
plt.ylabel("Number of Students")
plt.title("Students in Different Departments")
plt.grid(axis="y", alpha=0.3)
plt.show()

print("Why histogram is appropriate for Dataset A:")
print("Age is numerical and continuous data, so it can be grouped into bins.")

print()

print("Why bar chart is appropriate for Dataset B:")
print("Departments are separate categories, so each category gets its own bar.")

print()

print("Bins/classes vs categories:")
print("Bins group numerical values into intervals, while categories are distinct groups.")

print()

print("Why histogram bars are adjacent:")
print("The intervals in a histogram are continuous and represent connected ranges of values.")


# ==============================
# PROGRAM 6: SALARY DISTRIBUTION USING HISTOGRAM
# ==============================

import numpy as np
import matplotlib.pyplot as plt

salaries= [18, 20, 22, 23, 25, 26, 27, 28, 29, 30,
       31, 32, 33, 34, 35, 35, 36, 37, 38, 39, 40,
       41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51,
       52, 53, 54, 55, 56, 58, 60, 62, 65, 68, 70,
       72, 75, 80, 85, 95, 120, 150]

#Calculate mean and median
mean_salary = np.mean(salaries)
median_salary = np.median(salaries)

#Check for possible outliers using IQR
q1= np.percentile(salaries, 25)
q3= np.percentile(salaries, 75)
iqr= q3 - q1
upper_limit = q3 + 1.5 * iqr

outliers = [x for x in salaries if x > upper_limit]

#Plot the histogram
bins = [10, 30, 50, 70, 90, 110, 130, 151]

plt.hist(salaries, bins=bins, edgecolor="black")
plt.xlabel("Monthly Salary (₹ thousands)")
plt.ylabel("Number of Employees")
plt.title("Distribution of Monthly Salaries")
plt.grid(axis="y", alpha=0.3)
plt.show()

print("Mean salary:", round(mean_salary, 2), "thousand")
print("Median salary:", round(median_salary, 2), "thousand")
print("Q1:", round(q1, 2))
print("Q3:", round(q3, 2))
print("IQR:", round(iqr, 2))
print("Possible outliers:", outliers)
print("Shape: The distribution has a long tail towards higher salaries.")
print("Skewness: Positively skewed (right-skewed).")
print("The median is more appropriate for a typical employee's salary because it is less affected
by very high salaries.")


# ==============================
# PROGRAM 7: SEQUENTIAL PATTERN MINING (SPADE)
# ==============================

sequences = {
    1: ["A", "B", "C", "D"],
    2: ["A", "B", "D"],
    3: ["A", "C", "B", "D"],
    4: ["B", "C", "D"],
    5: ["A", "B", "C"],
    6: ["A", "B", "D"]
}

min_support = 3

#Create vertical ID-lists
vertical = {}

forsid,sequencein sequences.items():
    foreid,iteminenumerate(sequence):
        vertical.setdefault(item, []).append((sid, eid))

defsequential_join(left, right):
    result = []
    forsid1,eid1inleft:
        forsid2,eid2in right:
            ifsid1 == sid2 and eid2 > eid1:
                result.append((sid1, eid2))
    returnlist(dict.fromkeys(result))

#Findfrequent 1-item patterns
frequent={}

foritem, id_list in vertical.items():
    support = len(set(sid for sid, eid in id_list))
    ifsupport >= min_support:
        frequent[(item,)] = id_list

all_frequent = dict(frequent)
current = frequent

#Generate longer patterns using vertical joins
whilecurrent:
    next_level = {}
    forpattern, id_list in current.items():
        foritem, item_id_list in vertical.items():
            new_pattern = pattern + (item,)
            ifnew_pattern in all_frequent:
                continue
            joined = sequential_join(id_list, item_id_list)
            support = len(set(sid for sid, eid in joined))
            ifsupport >= min_support:
                next_level[new_pattern] = joined
    all_frequent.update(next_level)
    current= next_level

print("Minimum support:", min_support)
print()
print("Frequent sequential patterns:")

forpattern, id_list in sorted(all_frequent.items(), key=lambda x: (len(x[0]), x[0])):
    support = len(set(sid for sid, eid in id_list))
    print(f"{' -> '.join(pattern)} : {support}")

print()
print("Total frequent patterns:", len(all_frequent))


# ==============================
# PROGRAM 8: K-MEANS CLUSTERING
# ==============================

import math
import matplotlib.pyplot as plt

points = [
    [1, 2], [1.5, 1.8], [2, 2.5], [2.2, 1.9], [2.8, 2.7],
    [8, 8], [8.5, 8.2], [9, 9], [9.2, 8.5], [8.7, 9.3],
    [4, 5], [4.5, 5.2], [5, 4.5], [5.2, 5.5], [4.8, 4.8]
]

k=3
centroids = [[1, 2], [8, 8], [4, 5]]

defdistance(p1, p2):
    return math.sqrt((p1[0] - p2[0]) ** 2 + (p1[1] - p2[1]) ** 2)

#Assign points and update centroids
for_in range(10):
    clusters = [[] for _ in range(k)]
    forpoint in points:
        distances = [distance(point, centroid) for centroid in centroids]
        cluster = distances.index(min(distances))
        clusters[cluster].append(point)

    new_centroids = []
    forcluster in clusters:
        ifcluster:
            x_mean = sum(point[0] for point in cluster) / len(cluster)
            y_mean = sum(point[1] for point in cluster) / len(cluster)
            new_centroids.append([x_mean, y_mean])
        else:
            new_centroids.append([0, 0])

    ifnew_centroids == centroids:
        break
    centroids = new_centroids

#Finalassignment
clusters= [[] for _ in range(k)]
forpoint in points:
    distances = [distance(point, centroid) for centroid in centroids]
    cluster = distances.index(min(distances))
    clusters[cluster].append(point)

print("Final centroids:")
fori, centroid in enumerate(centroids):
    print(f"Cluster {i + 1}: ({centroid[0]:.2f}, {centroid[1]:.2f})")

print("\nCluster sizes:")
fori, cluster in enumerate(clusters):
    print(f"Cluster {i + 1}: {len(cluster)} points")

#Visualize the clusters
fori,cluster in enumerate(clusters):
    ifcluster:
        plt.scatter(
            [point[0] for point in cluster],
            [point[1] for point in cluster],
            label=f"Cluster {i + 1}"
        )

plt.scatter(
    [c[0] for c in centroids],
    [c[1] for c in centroids],
    marker="X",
    s=150,
    label="Centroids"
)

plt.xlabel("X")
plt.ylabel("Y")
plt.title("K-Means Clustering From Scratch")
plt.legend()
plt.grid(alpha=0.3)
plt.show()


# ==============================
# PROGRAM 9: PRINCIPAL COMPONENT ANALYSIS (PCA)
# ==============================

import numpy as np
import matplotlib.pyplot as plt
from sklearn.datasets import load_iris

iris = load_iris()
X = iris.data
y = iris.target
target_names = iris.target_names

#Center the data
X_mean = np.mean(X, axis=0)
X_centered = X - X_mean

#Calculate covariance matrix
cov_matrix = np.cov(X_centered, rowvar=False)

#Find eigenvalues and eigenvectors
eigenvalues, eigenvectors = np.linalg.eigh(cov_matrix)

indices = np.argsort(eigenvalues)[::-1]
eigenvalues = eigenvalues[indices]
eigenvectors = eigenvectors[:, indices]

#Select first two principal components
components = eigenvectors[:, :2]
X_pca = X_centered @ components

explained_variance = eigenvalues / np.sum(eigenvalues)

print("Original shape:", X.shape)
print("Reduced shape:", X_pca.shape)
print()
print("Eigenvalues:", np.round(eigenvalues, 4))
print("Explained variance ratio:", np.round(explained_variance, 4))
print()
print("Variance captured by first 2 components:",
      round(np.sum(explained_variance[:2]) * 100, 2), "%")

#Visualize the reduced data
fori,name in enumerate(target_names):
    plt.scatter(
        X_pca[y == i, 0],
        X_pca[y == i, 1],
        label=name
    )

plt.xlabel("Principal Component 1")
plt.ylabel("Principal Component 2")
plt.title("PCA   of   Iris   Dataset")
plt.legend()
plt.grid(alpha=0.3)
plt.show()


# ==============================
# PROGRAM 10: NON-LINEAR SVM
# ==============================

import numpy as np
import matplotlib.pyplot as plt

def make_datasets():
    rng = np.random.default_rng(7)
    datasets = {}

    # Two concentric circles
    n = 90
    angles = np.linspace(0, 2 * np.pi, n, endpoint=False)
    inner = np.column_stack((0.45 * np.cos(angles), 0.45 * np.sin(angles)))
    outer = np.column_stack((1.15 * np.cos(angles), 1.15 * np.sin(angles)))
    inner += rng.normal(0, 0.06, inner.shape)
    outer += rng.normal(0, 0.06, outer.shape)
    datasets["Concentric Circles"] = (np.vstack((inner, outer)), np.hstack((np.ones(n), -np.ones(n))))

    # Two moons built from parametric semicircles
    t = np.linspace(0, np.pi, n, endpoint=False)
    moon_a = np.column_stack((np.cos(t), np.sin(t)))
    moon_b = np.column_stack((1 - np.cos(t), 0.5 - np.sin(t)))
    moon_a += rng.normal(0, 0.07, moon_a.shape)
    moon_b += rng.normal(0, 0.07, moon_b.shape)
    datasets["Two Moons"] = (np.vstack((moon_a, moon_b)), np.hstack((np.ones(n), -np.ones(n))))

    # XOR-shaped clusters
    centers = [(-1, -1), (1, 1), (-1, 1), (1, -1)]
    labels = [1, 1, -1, -1]
    groups = []
    y_values = []
    for center, label in zip(centers, labels):
        groups.append(rng.normal(center, 0.22, size=(45, 2)))
        y_values.extend([label] * 45)
    datasets["XOR Clusters"] = (np.vstack(groups), np.array(y_values))
    return datasets


def rbf_kernel_matrix(X, gamma):
    sq = np.sum(X * X, axis=1)
    distances = sq[:, None] + sq[None, :] - 2 * X @ X.T
    return np.exp(-gamma * np.maximum(distances, 0))


def train_svm(X, y, C=10.0, gamma=1.0, tolerance=1e-3, max_passes=12, max_iter=12000):
    n = len(X)
    K = rbf_kernel_matrix(X, gamma)
    alpha = np.zeros(n)
    bias = 0.0
    passes = 0
    iterations = 0
    rng = np.random.default_rng(17)

    while passes < max_passes and iterations < max_iter:
        changed = 0
        for i in range(n):
            decision_i = np.sum(alpha * y * K[:, i]) + bias
            error_i = decision_i - y[i]
            if ((y[i] * error_i < -tolerance and alpha[i] < C) or
                    (y[i] * error_i > tolerance and alpha[i] > 0)):
                j = int(rng.integers(0, n - 1))
                if j >= i:
                    j += 1
                decision_j = np.sum(alpha * y * K[:, j]) + bias
                error_j = decision_j - y[j]
                old_i, old_j = alpha[i], alpha[j]

                if y[i] != y[j]:
                    low = max(0.0, old_j - old_i)
                    high = min(C, C + old_j - old_i)
                else:
                    low = max(0.0, old_i + old_j - C)
                    high = min(C, old_i + old_j)
                if low == high:
                    continue

                eta = 2 * K[i, j] - K[i, i] - K[j, j]
                if eta >= 0:
                    continue
                alpha[j] -= y[j] * (error_i - error_j) / eta
                alpha[j] = min(high, max(low, alpha[j]))

                if abs(alpha[j] - old_j) < 1e-5:
                    alpha[j] = old_j
                    continue
                alpha[i] += y[i] * y[j] * (old_j - alpha[j])

                b1 = (bias - error_i
                      - y[i] * (alpha[i] - old_i) * K[i, i]
                      - y[j] * (alpha[j] - old_j) * K[i, j])
                b2 = (bias - error_j
                      - y[i] * (alpha[i] - old_i) * K[i, j]
                      - y[j] * (alpha[j] - old_j) * K[j, j])
                if 0 < alpha[i] < C:
                    bias = b1
                elif 0 < alpha[j] < C:
                    bias = b2
                else:
                    bias = (b1 + b2) / 2
                changed += 1
        iterations += 1
        passes = passes + 1 if changed == 0 else 0

    support = alpha > 1e-6
    return X[support], y[support], alpha[support], bias


def svm_predict(X_train, y_train, support_X, support_y, support_alpha, bias, X_test, gamma=1.0):
    sq_test = np.sum(X_test * X_test, axis=1)[:, None]
    sq_train = np.sum(support_X * support_X, axis=1)[None, :]
    distances = sq_test + sq_train - 2 * X_test @ support_X.T
    kernels = np.exp(-gamma * np.maximum(distances, 0))
    return np.sign(kernels @ (support_alpha * support_y) + bias)


def run_svm():
    datasets = make_datasets()
    fig, axes = plt.subplots(1, 3, figsize=(12, 3.8))
    for ax, (name, (X, y)) in zip(axes, datasets.items()):
        support_X, support_y, support_alpha, bias = train_svm(X, y, C=10, gamma=1.5)
        predictions = svm_predict(X, y, support_X, support_y, support_alpha, bias, X, gamma=1.5)
        accuracy = np.mean(predictions == y) * 100
        xx, yy = np.meshgrid(np.linspace(X[:, 0].min() - 0.3, X[:, 0].max() + 0.3, 160),
                             np.linspace(X[:, 1].min() - 0.3, X[:, 1].max() + 0.3, 160))
        grid = np.c_[xx.ravel(), yy.ravel()]
        zz = svm_predict(X, y, support_X, support_y, support_alpha, bias, grid, gamma=1.5).reshape(xx.shape)
        ax.contourf(xx, yy, zz, levels=[-1, 0, 1], alpha=0.18)
        ax.scatter(X[y == 1, 0], X[y == 1, 1], s=12, label="Class +1")
        ax.scatter(X[y == -1, 0], X[y == -1, 1], s=12, label="Class -1")
        ax.scatter(
            support_X[:, 0], support_X[:, 1], s=25,
            facecolors="none", edgecolors="black",
            label="Support vectors"
        )
        ax.set_title(name + "\nAccuracy: %.1f%%" % accuracy)
        ax.set_xlabel("Feature 1")
        ax.set_ylabel("Feature 2")
        ax.grid(alpha=0.2)
    axes[0].legend(fontsize=6, loc="best")
    fig.suptitle("Non-Linear SVM with RBF Kernel (SMO from Scratch)")
    fig.tight_layout()
    plt.show()
    print("Kernel: RBF")
    print("Optimization: Sequential Minimal Optimization (SMO)")
    for name, (X, y) in datasets.items():
        sx, sy, sa, b = train_svm(X, y, C=10, gamma=1.5)
        pred = svm_predict(X, y, sx, sy, sa, b, X, gamma=1.5)
        print("{}: accuracy = {:.2f}%, support vectors = {}".format(name, np.mean(pred == y) * 100, len(sx)))
    print("Decision boundaries plotted for all three datasets.")
    plt.close(fig)

if __name__ == "__main__":
    run_svm()


# ==============================
# PROGRAM 11: DBSCAN CLUSTERING
# ==============================

import numpy as np
import matplotlib.pyplot as plt

def region_query(points, point_index, eps):
    neighbors = []
    for i, point in enumerate(points):
        dx = points[point_index][0] - point[0]
        dy = points[point_index][1] - point[1]
        if (dx * dx + dy * dy) ** 0.5 <= eps:
            neighbors.append(i)
    return neighbors


def dbscan(points, eps, min_points):
    labels = [None] * len(points)
    cluster_id = 0
    for i in range(len(points)):
        if labels[i] is not None:
            continue
        neighbors = region_query(points, i, eps)
        if len(neighbors) < min_points:
            labels[i] = -1
            continue
        labels[i] = cluster_id
        seeds = neighbors[:]
        position = 0
        while position < len(seeds):
            current = seeds[position]
            if labels[current] == -1:
                labels[current] = cluster_id
            if labels[current] is not None:
                position += 1
                continue
            labels[current] = cluster_id
            current_neighbors = region_query(points, current, eps)
            if len(current_neighbors) >= min_points:
                for neighbor in current_neighbors:
                     if neighbor not in seeds:
                         seeds.append(neighbor)
            position += 1
        cluster_id += 1
    return labels


def run_dbscan():
    rng = np.random.default_rng(12)
    cluster_a = rng.normal(loc=(-1.5, -0.6), scale=0.22, size=(35, 2))
    cluster_b = rng.normal(loc=(1.1, 1.0), scale=0.25, size=(35, 2))
    cluster_c = rng.normal(loc=(1.6, -1.2), scale=0.20, size=(30, 2))
    noise = rng.uniform(low=(-2.5, -1.8), high=(2.5, 2.0), size=(12, 2))
    points = np.vstack((cluster_a, cluster_b, cluster_c, noise))
    labels = dbscan(points.tolist(), eps=0.48, min_points=5)
    cluster_ids = sorted(set(label for label in labels if label != -1))
    noise_count = labels.count(-1)
    print("DBSCAN clustering from scratch")
    print("Epsilon:", 0.48)
    print("Minimum points:", 5)
    print("Number of clusters:", len(cluster_ids))
    for cluster in cluster_ids:
        print("Cluster {}: {} points".format(cluster + 1, labels.count(cluster)))
    print("Noise points:", noise_count)

    plt.figure(figsize=(6.6, 4.6))
    for cluster in cluster_ids:
        selected = np.array([point for point, label in zip(points, labels) if label == cluster])
        plt.scatter(selected[:, 0], selected[:, 1], s=24, label="Cluster {}".format(cluster + 1))
    if noise_count:
        selected = np.array([point for point, label in zip(points, labels) if label == -1])
        plt.scatter(selected[:, 0], selected[:, 1], s=28, marker="x", label="Noise")
    plt.xlabel("Feature 1")
    plt.ylabel("Feature 2")
    plt.title("DBSCAN Clustering from Scratch")
    plt.legend()
    plt.grid(alpha=0.25)
    plt.show()
    plt.close()

if __name__ == "__main__":
    run_dbscan()


# ==============================
# PROGRAM 12: K-NEAREST NEIGHBOURS (KNN)
# ==============================

def euclidean_distance(point_a, point_b):
    total = 0
    for i in range(len(point_a)):
        total += (point_a[i] - point_b[i]) ** 2
    return total ** 0.5


def predict_knn(training_data, test_point, k):
    distances = []
    for features, label in training_data:
        distance = euclidean_distance(features, test_point)
        distances.append((distance, label))
    distances.sort(key=lambda item: item[0])

    votes = {}
    for distance, label in distances[:k]:
        votes[label] = votes.get(label, 0) + 1
    best_label = None
    best_votes = -1
    for label, count in votes.items():
        if count > best_votes:
            best_label = label
            best_votes = count
    return best_label


def run_knn():
    # Each row contains [petal length, petal width], followed by the flower class.
    training_data = [
        ([1.4, 0.2], "Setosa"), ([1.5, 0.2], "Setosa"),
        ([1.3, 0.3], "Setosa"), ([1.6, 0.4], "Setosa"),
        ([4.1, 1.3], "Versicolor"), ([4.5, 1.5], "Versicolor"),
        ([4.7, 1.4], "Versicolor"), ([4.4, 1.4], "Versicolor"),
        ([5.5, 2.0], "Virginica"), ([5.8, 2.2], "Virginica"),
        ([6.1, 1.9], "Virginica"), ([5.6, 2.1], "Virginica")
    ]
    test_data = [
        ([1.4, 0.1], "Setosa"),
        ([4.6, 1.6], "Versicolor"),
        ([5.9, 2.0], "Virginica"),
        ([4.0, 1.2], "Versicolor"),
        ([1.7, 0.3], "Setosa"),
        ([6.2, 2.3], "Virginica")
    ]
    k = 3
    correct = 0
    print("K-Nearest Neighbours from Scratch")
    print("K value:", k)
    print("Test results:")
    for features, actual in test_data:
        predicted = predict_knn(training_data, features, k)
        if predicted == actual:
            correct += 1
        print("Features: {} | Actual: {} | Predicted: {}".format(features, actual, predicted))
    accuracy = correct / len(test_data) * 100
    print("Accuracy: {}/{} = {:.2f}%".format(correct, len(test_data), accuracy))

if __name__ == "__main__":
    run_knn()
