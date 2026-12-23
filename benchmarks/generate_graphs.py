
import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

# Project directories
BASE_DIR = Path(__file__).resolve().parent.parent
CSV_FILE = BASE_DIR / "benchmarks" / "benchmark_results.csv"
GRAPH_DIR = BASE_DIR / "graphs"

GRAPH_DIR.mkdir(exist_ok=True)

# Read actual C++ benchmark results
df = pd.read_csv(CSV_FILE)

operations = {
    "Search": "Search_us",
    "Insertion": "Insert_us",
    "Deletion": "Delete_us",
    "Update": "Update_us"
}

for operation, column in operations.items():

    fig, ax = plt.subplots(figsize=(9, 5))

    bars = ax.bar(df["Structure"], df[column])

    ax.set_title(f"{operation} Time Comparison")
    ax.set_xlabel("Data Structure")
    ax.set_ylabel("Average Execution Time (microseconds)")

    # Log scale makes large timing differences easier to compare
    ax.set_yscale("log")

    ax.grid(axis="y", linestyle="--", alpha=0.4)
    ax.set_axisbelow(True)

    # Display actual benchmark values
    for bar, value in zip(bars, df[column]):
        ax.annotate(
            f"{value:,.3f}",
            (bar.get_x() + bar.get_width() / 2, bar.get_height()),
            xytext=(0, 7),
            textcoords="offset points",
            ha="center",
            fontsize=9
        )

    plt.xticks(rotation=10, ha="right")
    plt.tight_layout()

    filename = f"{operation.lower()}_comparison.png"
    plt.savefig(GRAPH_DIR / filename, dpi=300, bbox_inches="tight")

    plt.close()

print("All benchmark graphs generated successfully!")

for operation in operations:
    print(f"graphs/{operation.lower()}_comparison.png")
