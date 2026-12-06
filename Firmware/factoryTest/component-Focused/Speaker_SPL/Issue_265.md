# Issue #265 – Document Procedure, Measure and Correlate Sound Pressure Levels at Krake Development Locations LB, UK, Maryville, Austin

Source: https://github.com/PubInv/krake/issues/265

**Is your feature request related to a problem? Please describe.**
_A clear and concise description of what the problem is. Ex. I'm always frustrated when [...]_

I am always frustrated when talking about sound without quantifying the conversation.
 
**Describe the solution you'd like**
_A clear and concise description of what you want to happen._

All Krake developers need a SPL (Sound Pressure Level) meter.  Lets try to use our smart phones.

A standard (described and documented)  test setup at all locations for which we compare / correlate measurements of SPL.

Audio Files
We need useful test files to put on the SD card in Krake Mini MP3 player.  

1. Audio sweep at full (and possibly reduced amplitude),
2. Steady test tones at a set of frequencies which are TBD. 
3. White noise, pink noise.  
4. Music. 
5. The sound of Crake (loud, repetitive krek-krek of the male corn crake or the high-pitched "kee-krrrrr" of the dot-winged crake)
6. Alarm sounds

 
**Describe alternatives you've considered**
_A clear and concise description of any alternative solutions or features you've considered._
 
 Lee documented some SPL Measurement Details  in issue #124 


## Discussion

### nk25719 – 2025-11-06T19:08:56Z

@courtneyludick take into consideration when working on the speaker, thank you.

---

### RobertLRead – 2026-03-22T17:21:00Z

@courtneyludick do you need me to purchase a "Sound Pressure Level" meter for you?

---

### courtneyludick – 2026-08-15T16:20:49Z

[Krake_Audio_Test_Files.zip](https://github.com/user-attachments/files/31104663/Krake_Audio_Test_Files.zip)
[Krake_SPL_Test_Simple.docx](https://github.com/user-attachments/files/31104662/Krake_SPL_Test_Simple.docx)

---

### ForrestErickson – 2026-08-17T14:51:12Z

## Test Files Error
I am not able to download the "Krake_Audio_Test_Files.zip". I get a server error.

## Test Plane Notes
I have read the "[Krake_SPL_Test_Simple.docx](https://github.com/user-attachments/files/31104662/Krake_SPL_Test_Simple.docx)" and find it a good start and it identifies important details we must add.

FYI my past test were in a confined space which would NOT meet the "Quiet space: away from walls (>1 m), so echoes don't distort the reading." requirement.  It is best we make the test in an unconfined quite space. I intend to try out of doors facing an up hill slope which will not reflect back to me.


---

### courtneyludick – 2026-08-17T16:29:19Z

updated 

[Krake_SPL_Test_Simple.docx](https://github.com/user-attachments/files/31149229/Krake_SPL_Test_Simple.docx)

---

### courtneyludick – 2026-09-13T15:49:47Z

We experimented with the different audio files and loaded them onto the SD card and got them to play. We altered the copy_to_sd.sh script to copy the tentative list of files and carried out a tentative SPL measure in dBA on the Mengsen SPL meters in Tennesse, US & Dundee, Scotland. 

At the time we were unsure of the amplitude of the test file ( Lee has since determined the 1KHz test tone is NOT at full scale) & carried out the measurement in an uncontrolled test environment approximately  1m apart .  
Despite this 
US0014 at 1KZh at 100% Volume is 91.5dBA
UK001 01_1kHz_reference_tone_-6Db at 100% volume = 92.3dBA

---

### courtneyludick – 2026-09-13T15:51:23Z

i have uploaded a variety of test tones:
https://drive.google.com/drive/folders/1JVA4FqjUrrfwZKrms1IXTA73Jl3OFjCY?usp=drive_link 
the read me out lines the working principle of each copy_to_sd.sh and files required


---

### courtneyludick – 2026-09-13T15:57:40Z

Using an audio spectrum analyser ( an app made by RTA (FFT/Spectogram) available on apple and android device) we played a variety of sweeps watching for the frequency at which excessive sound occurs in the aim of identifying the exact frequency and producing a test tone at this frequency to determine where the excess noise is produced from. 

US0014 set for volume at 50% and using the audio sweep the SPL meter measured 75dBA.
UK0001 similar setup 79.2 dBA.


---

### courtneyludick – 2026-09-14T16:42:49Z

Discussion regarding eliminating/ minimising audio reflection:
The SoundLAB / Eagle L018A speaker has a sensitivity (SPL) rating of 88 dBV/Pa (typically equivalent to 88 dB @ 1W/1m). [[1](https://audiophonicmalta.com/products/professional-audio/chassis-speakers-tweeters/soundlab-l018a)] (https://audiophonicmalta.com/products/professional-audio/chassis-speakers-tweeters/soundlab-l018a)
Performance Profile
Sensitivity / SPL: 88 dB
Frequency Response: [1](https://audiophonicmalta.com/products/professional-audio/chassis-speakers-tweeters/soundlab-l018a)20 Hz – 16,000 Hz
Resonant Frequency (Fs): 120 Hz [1] (https://audiophonicmalta.com/products/professional-audio/chassis-speakers-tweeters/soundlab-l018a)

Real-World Impact
When you install this 3-inch driver into a real room, physical floor placement changes things drastically:
The "Floor Bounce" Effect: If you place the finished speaker close to the floor, the sound waves will bounce off the ground and recombine with the direct sound. This creates "boundary reinforcement," artificially boosting the lower frequencies (near its 120 Hz limit) by up to 3 dB to 6 dB. 
High-Frequency Loss: Because high frequencies are incredibly directional, if the speaker sits low on the floor and is not angled up at your ears, you will lose the top-end clarity provided by its chrome high-frequency dome


Method 1: The Ground Plane Measurement (Best for Enclosures)

Instead of trying to eliminate floor reflections, this method actively uses the floor to create a predictable, mathematically consistent measurement. It is the industry standard for outdoor or large-room testing.
The Setup: Place your speaker enclosure directly on the floor (ideally a hard, flat surface like concrete, laminate, or short-pile carpet) tilted forward slightly.
Microphone Placement: Place your measurement microphone directly on the floor exactly 1 or 2 metres away, pointed directly at the speaker's chrome dust cap.
Why it works: By placing the microphone flat against the floor, the direct sound wave from the speaker and the reflection from the floor arrive at the microphone capsule at exactly the same instant. This completely eliminates the phase cancellation (comb filtering) that ruins normal room measurements.
The Correction Factor: Because the floor acts as a perfect boundary mirror, it boosts the signal by exactly 6 dB. To find your true free-space SPL rating, simply subtract 6 dB from your final measurement.

Method 2: If you want to measure the speaker suspended off the floor, you can use free acoustic software (like REW - Room EQ Wizard) to digitally cut out the room reflections.
The Setup: Place your enclosure on a high stand or table right in the middle of your largest room. Try to get it at least 1 to 1.5 metres away from the floor, ceiling, and walls.
Microphone Placement: Position your microphone on a stand exactly 1 metre away, aligned perfectly on-axis with the centre of the speaker cone.
How it works (Time Gating): Sound travels at roughly 343 metres per second. The direct sound from the speaker hits the microphone first. A few milliseconds later, the echo bouncing off the floor hits the microphone.
The Software Trick: In your measurement software, you set an "impulse response gate" (a window of time). You tell the software to only look at the first 3 to 5 milliseconds of data and ignore everything after that. This completely deletes the floor reflection from your graph, leaving you with a perfectly clean, anechoic measurement down to a certain frequency limit.

---

### courtneyludick – 2026-09-14T17:15:49Z

SPL 
US0014 :78.4dBA approx on ground 1m away outside volume 50%

<img width="1024" height="473" alt="Image" src="https://github.com/user-attachments/assets/d0a12820-ec9b-4dc1-8bc1-28273dff7d27" />
peak hold function on 
envelope more stable than indoor measurement 
at freq below 500hz there is alot less response
above 500hz the response is generally higher
deep hole in response above 8kHz

<img width="1024" height="473" alt="Image" src="https://github.com/user-attachments/assets/53cc47f2-4efd-4b90-b857-91f914e7acc4" />
noteable points:
3khz
1688Hz

<img width="1024" height="473" alt="Image" src="https://github.com/user-attachments/assets/0d26ae30-017b-46e9-b378-4f9ca3d8f076" />

---

### courtneyludick – 2026-09-14T17:18:46Z

open air set up Tennessee 

<img width="1024" height="767" alt="Image" src="https://github.com/user-attachments/assets/4158d222-6014-4076-98c3-49cba627e418" />

<img width="1024" height="767" alt="Image" src="https://github.com/user-attachments/assets/fd0dae5d-f941-40db-ac04-0006fac55284" />

velocity = wavelength x frequency 
1khz=1ft
100hz=10ft
20hz=50ft

deep drop at 10KHz
wavelength at ~3cm

4.5cm wavelength we would have cancellation- probable given enclosure size
 

[292-436--grs-3fr-4-spec-sheet.pdf](https://github.com/user-attachments/files/32203877/292-436--grs-3fr-4-spec-sheet.pdf)


---

### courtneyludick – 2026-09-14T17:32:00Z

action points :
1khz reference tone - measure it at 1m outdoors
measure with spl meter and sound analyser app


repeat uk & indoor & outdoor

---

### ForrestErickson – 2026-09-21T17:45:40Z

## Work On 20260921 

Nagham programed an SD card and got audio sweeps and the noise file to play just like Courtny and Lee.

Nagham and Lee then programmed SD card with file "copy_to_sd_sweep_and_test_tones.sh"
This bash script loads files:

```
MP3_FILES=(
    "${SRC_DIR}/Ok000.mp3"
    "${SRC_DIR}/sweep_full_-6dBFS.mp3"
    "${SRC_DIR}/sweep_100-1000Hz.mp3"
    "${SRC_DIR}/tone_02_125Hz.mp3"
    "${SRC_DIR}/tone_05_250Hz.mp3"
    "${SRC_DIR}/tone_08_500Hz.mp3"

```

Lee confirms that sending alarm 3 causes the 125 Hz tone and the door on the back of the Krake (Top shell) rattles when the orientation of the Krake is tipped about relative to earth.

<img width="511" height="477" alt="Image" src="https://github.com/user-attachments/assets/cb1e5736-0fdc-46b1-bb36-c99c631372ff" />  

>  Krake is resting on a table top, upside down and tipped for one of the positions where the ratteling is most noticable.

Notes on US0014  
<img width="567" height="539" alt="Image" src="https://github.com/user-attachments/assets/0c0ec65f-dace-4f6f-bbc8-8e0b74acaba4" />  
This is marked as a true DF Player.



---

### courtneyludick – 2026-09-21T18:22:01Z

UK Test results 50% volume outside 1m distance 
78.4dBA -79.0dBA
Spl meter sent to peak hold 
sweep_full_-6dBFS.mp3 file used 

Unsure of alarm level as relative to the bash script used. 


Next step repeat SPL test with test tones: "copy_to_sd_sweep_and_test_tones.sh"
This bash script loads files:

MP3_FILES=(
    "${SRC_DIR}/Ok000.mp3"
    "${SRC_DIR}/sweep_full_-6dBFS.mp3"
    "${SRC_DIR}/sweep_100-1000Hz.mp3"
    "${SRC_DIR}/tone_02_125Hz.mp3"
    "${SRC_DIR}/tone_05_250Hz.mp3"
    "${SRC_DIR}/tone_08_500Hz.mp3"


---

### ForrestErickson – 2026-09-30T19:04:00Z

# Measurement Summary
Audio sweep max measurement. 
 
## Measurements in USA
On US0014 measure SPL.
SPL meter set to "Max" hold.  Reset after each sweep terminates.
SPL meter and Krake on concrete ground out of doors 1m apart on concrete driveway.
sweep_full_-6dBFS.mp3 file used (Alarm a1)
Lee had to sand behind Krake for more correct SPL. It measured a bit higher (1.3 dBA) when near the SPL meter.
Device under test on 20290930 has Mini MP3 player with TD5580A IC.

### Results
| **DUT** 	| **Test Condition**       	| **SPL @ Volum 50%** 	| **SPL @ Volum 100%** 	| **Test File**                   	| **Results** 	| **Notes**                          	|
|---------	|--------------------------	|---------------------	|----------------------	|---------------------------------	|-------------	|------------------------------------	|
| US0014  	| SPL peak hold at 1 Meter 	| 82.5                	| 99.7                 	| a1 alarm, sweep_full_-6dBFS.mp3 	|             	| Device reset on 100%<br>Not on 50% 	|
| US0014  	| SPL peak hold at 1 Meter 	| 82.2                	| 99.4                 	| a1 alarm, sweep_full_-6dBFS.mp3 	|             	| Device reset on 100%               	|
| US0014  	| SPL peak hold at 1 Meter 	| 81.9                	| 99.5                 	| a1 alarm, sweep_full_-6dBFS.mp3 	|             	| Device reset on 100%               	|
|         	|               **AVG = ** 	| 82.2                	| 99.5                 	|                                 	|             	| Not on 50%                         	|
|         	|                          	|                     	|                      	|                                 	|             	|                                    	|

### DUT Broker notes 

<img width="1151" height="258" alt="Image" src="https://github.com/user-attachments/assets/375d628f-f446-4b8f-aeb4-130b1cac3319" />


## Measurements in UK
On UK0001 measure SPL.
SPL meter sent to peak hold.
SPL meter and Krake on concrete ground out of doors 1m apart.
sweep_full_-6dBFS.mp3 file used (Alarm a1)
 It measured a bit higher (1.3 dBA) when near the SPL meter.

Device under test on 2029???? has ??Mini MP3 player with TD5580A IC.
| **DUT** 	| **Test Condition**       	| **SPL @ Volum 50%** 	| **SPL @ Volum 100%** 	| **Test File**                   	| **Results** 	| **Notes** 	|
|---------	|--------------------------	|---------------------	|----------------------	|---------------------------------	|-------------	|-----------	|
| UK001   	| SPL peak hold at 1 Meter 	|         79.0            	|                      	| a1 alarm, sweep_full_-6dBFS.mp3 	|             	|           	|
| UK001   	| SPL peak hold at 1 Meter 	|            79.3       	|                      	| a1 alarm, sweep_full_-6dBFS.mp3 	|             	|           	|
| UK001   	| SPL peak hold at 1 Meter 	|            79.2         	|                      	| a1 alarm, sweep_full_-6dBFS.mp3 	|             	|           	|
|         	|               **AVG = ** 	|             79.17        	|                      	|                                 	|             	|           	|
|         	|                          	|                     	|                      	|                                 	|             	|           	|

---

