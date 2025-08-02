import pandas as pd
import matplotlib.pyplot as plt
import matplotlib.ticker as mticker
import os

def abbreviate_number(number, abbreviation_type = "Normal"):
    number = int(number)
    if abbreviation_type == "Bytes":
        print(number)
        abbreviations = ["", "Ki", "Mi", "Gi", "Ti", "Pi", "Ei"]
        base = 1024
    elif abbreviation_type == "Normal":
        abbreviations = ["", "K", "M", "B"]
        base = 1000
    else:
        return "Invalid abbreviation type."

    magnitude = 0
    while abs(number) >= base and magnitude < len(abbreviations) - 1:
        number /= base
        magnitude += 1

    #print(number)
    return f"{number:.0f}{abbreviations[magnitude]}"

bnw =['lightgray','dimgray','darkgray','black']

# Read the CSV file into a DataFrame and remove space before column names
df = pd.read_csv('mdab.csv', sep=', ')

grouped = df.groupby(['Operation', 'Library', 'Size'])['Time'].mean().reset_index()


operations = grouped['Operation'].unique()
libraries = grouped['Library'].unique()
sizes = grouped['Size'].unique()

for operation in operations:

    df = grouped[(grouped['Operation'] == operation)]
    df = df[['Library', 'Size', 'Time']]
    df = df.pivot(index='Size', columns='Library', values='Time')

    fig, axes = plt.subplots(nrows=2, gridspec_kw=dict(height_ratios=[3,1]))
    df.plot(ax = axes[0], kind='bar', use_index = True, width=.8, color=bnw)


    plt.suptitle(operation, size = 10)
    axes[0].legend(loc = "best", fontsize="xx-small", ncol=3)
    
    axes[0].tick_params(axis='both', which='major', labelsize=6)
    axes[0].set_ylabel("Time (s)", fontsize=6)
    ylabel = "Time (s)" if "time" in operation else " Memory size (Bytes)"
    axes[0].set_ylabel(ylabel, fontsize=6)
    axes[0].set_xlabel("Square Matrix Size", fontsize=6)
    
    ticks_loc = [round(x, 2) for x in axes[0].get_yticks()]
    axes[0].yaxis.set_major_locator(mticker.FixedLocator(ticks_loc))
    y_labels = [abbreviate_number(int(x), "Bytes" if "memory" in operation else "Normal") for x in ticks_loc]
    axes[0].set_yticklabels(y_labels)


    axes[0].set_yticklabels(y_labels)
    
    x_labels = [abbreviate_number(x.get_text()) for x in axes[0].get_xticklabels()]
    axes[0].set_xticklabels(x_labels)


    #table
    rowslabels = df.columns.tolist()
    colslabels = ['min', 'mean', 'max']
    tabledata = []
    for i in rowslabels:
        data = [x for x in [df[i].min(), df[i].mean(), df[i].max()]]
        try:
            #abbreviate numbers according to the operation
            data = [abbreviate_number(x, "Bytes" if "memory" in operation else "Normal") for x in data]    
        except BaseException:
            pass
        tabledata.append(data)
    axes[1].axis('off')
    axes[1] = plt.table(
        cellText=tabledata,
        rowLabels=rowslabels,
        colLabels=colslabels,
        loc='center',
        cellLoc='center',
        colWidths=[.12 for x in colslabels])
    axes[1].scale(1,1.7)    
    axes[1].auto_set_font_size(False)
    axes[1].set_fontsize(5)
    

    fig.set_size_inches(3.2, 2.5)
    fig.tight_layout(h_pad=0, w_pad=0)

    #make the figure as compact as possible
    fig.subplots_adjust(top=.9, bottom=.08)


    #save figure in svg format in folder "plots" and create folder if it doesn't exist
    
    if not os.path.exists("plots"):
        os.makedirs("plots")
    plt.savefig("plots/" + operation + ".pdf", format="pdf")
    plt.savefig("plots/" + operation + ".svg", format="svg")

    #plt.show()