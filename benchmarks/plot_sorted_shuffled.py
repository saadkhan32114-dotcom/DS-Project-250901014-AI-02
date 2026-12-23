
import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

BASE_DIR = Path(__file__).resolve().parent
CSV_FILE = BASE_DIR / "sorted_shuffled_results.csv"
OUTPUT_DIR = BASE_DIR / "graphs"

OUTPUT_DIR.mkdir(exist_ok=True)

df = pd.read_csv(CSV_FILE)

# Insertion comparison
insertion = df.pivot(
    index="Structure",
    columns="Order",
    values="Insertion_us"
)

ax = insertion.plot(kind="bar", figsize=(10, 6))
ax.set_title("Sorted vs Shuffled Dataset - Insertion Time")
ax.set_xlabel("Data Structure")
ax.set_ylabel("Execution Time (microseconds)")
ax.set_yscale("log")
ax.legend(title="Dataset Order")
plt.xticks(rotation=0)
plt.tight_layout()
plt.savefig(OUTPUT_DIR / "sorted_shuffled_insertion.png", dpi=300)
plt.close()

# Search comparison
search = df.pivot(
    index="Structure",
    columns="Order",
    values="Search_us"
)

ax = search.plot(kind="bar", figsize=(10, 6))
ax.set_title("Sorted vs Shuffled Dataset - Search Time")
ax.set_xlabel("Data Structure")
ax.set_ylabel("Execution Time (microseconds)")
ax.legend(title="Dataset Order")
plt.xticks(rotation=0)
plt.tight_layout()
plt.savefig(OUTPUT_DIR / "sorted_shuffled_search.png", dpi=300)
plt.close()

print("Graphs generated successfully!")
print("Output folder:", OUTPUT_DIR)
