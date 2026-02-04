import re
import inquirer
from pathlib import Path

def add_HRT_task():
    print("Function to add HRT task")
    # Implementation for adding HRT task

def add_SRT_task():
    print("Function to add SRT task")
    # Implementation for adding SRT task


def find_profiles_dir() -> Path:
    p = Path(__file__).resolve().parent
    while True:
        candidate = p / "profiles"
        if candidate.is_dir():
            return candidate
        if p.parent == p:  # root filesystem
            break
        p = p.parent

    raise FileNotFoundError(
        "Could not find 'profiles' directory in any parent directories."
    )


def get_next_profile_dir(profiles_dir: Path) -> Path:
    i = 0
    while True:
        path = profiles_dir / f"python-profile{i}"
        if not path.exists():
            path.mkdir(parents=True, exist_ok=True)
            return path
        i += 1


def write_alloc_config(profile_dir: Path, static_val: int, dynamic_val: int) -> Path:
    task_config_path = profile_dir / "CustomConfig.h"
    with open(task_config_path, "w", encoding="utf-8") as f:
        f.write(f"#define configSUPPORT_STATIC_ALLOCATION          {static_val}\n")
        f.write(f"#define configSUPPORT_DYNAMIC_ALLOCATION         {dynamic_val}\n\n")
    return task_config_path





def allocation_type():
    questions = [
        inquirer.List('allocation',
                          message= "Select which type of allocation you want to use (select option with spacebar and then press enter)",
                          choices=['Static', 'Dynamic'],
                        ),
    ]
    answers = inquirer.prompt(questions)
    selected = answers["allocation"]
    static_val = 1 if "Static" in selected else 0
    dynamic_val = 1 if "Dynamic" in selected else 0
    return static_val, dynamic_val


def main():
    static_val, dynamic_val = allocation_type()

    while True:
        questions = [
            inquirer.List('choice',
                message='What do you want to do (select with "enter")?',
                choices=['Select subframe per major',
                         'Select subframe duration',
                         'Create new HRT task',
                         'Create new SRT task',
                         'Save and exit',
                         'Exit without saving'
                        ]
            )
        ]
        answers = inquirer.prompt(questions)

        if not answers:
            return
        
        if answers['choice'] == 'Select subframe per major':
            print("Selecting subframe per major...")
            # Add logic to select subframe per major
        elif answers['choice'] == 'Select subframe duration':
            print("Selecting subframe duration...")
            # Add logic to select subframe duration
        elif answers['choice'] == 'Create new HRT task':
            print("Creating new HRT task...")
            # Add logic to create new HRT task
        elif answers['choice'] == 'Create new SRT task':
            print("Creating new SRT task...")
            # Add logic to create new SRT task
        
        elif answers['choice'] == 'Save and exit':
            print("Saving and exiting...")
            profiles_dir = find_profiles_dir() # finds the profiles directory
            next_profile_dir = get_next_profile_dir(profiles_dir) # gets next available number for next profile directory
            task_config_path = write_alloc_config(next_profile_dir, static_val, dynamic_val)
            print(f"Saved: {task_config_path}")
            return
        
        
        elif answers['choice'] == 'Exit without saving':
            questions = [
                inquirer.List('exit without saving',
                              message = "Are you sure you want to exit? All your saves will be lost",
                              choices=['Yes', 'No'],
                              default="No",
                              )                
            ]

            answers = inquirer.prompt(questions)
            if(answers['exit without saving'] == 'Yes'):
                print("Exiting without saving...")
                return
            
            




if __name__ == "__main__":    
    main()

