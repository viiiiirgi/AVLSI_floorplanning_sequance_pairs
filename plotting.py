import os
import pandas as pd
import matplotlib.pyplot as plt

os.makedirs("plots", exist_ok=True)

# --- convergence plots ---
for f in os.listdir("output"):
    if f.endswith(".csv") and not f.endswith("_floorplan.csv"):
        df = pd.read_csv("output/"+f)
        plt.figure()
        plt.plot(df["iteration"], df["best_area"])
        plt.xlabel("Iteration")
        plt.ylabel("Best Area")
        plt.title(f.replace(".csv",""))
        plt.grid()
        plt.savefig("plots/"+f.replace(".csv",".png"))
        plt.close()

# --- floorplan plots ---
for f in os.listdir("output"):
    if f.endswith("_floorplan.csv"):
        df = pd.read_csv("output/"+f)
        plt.figure(figsize=(6,6))
        for _,r in df.iterrows():
            plt.gca().add_patch(
                plt.Rectangle((r.x,r.y),r.w,r.h,fill=False)
            )
            plt.text(r.x+r.w/2,r.y+r.h/2,int(r.id),
                     ha="center",va="center")
        plt.axis("equal")
        plt.grid()
        plt.title(f.replace("_floorplan.csv",""))
        plt.savefig("plots/"+f.replace(".csv",".png"))
        plt.close()
