AI RECYCLING VISION STATION - SETUP (MIS Science + Math + ICT, Project 11)

Files: index.html, recycling_leds.ino
Website: upload index.html to a GitHub repository, e.g. RecyclingAI.
1. Settings > Pages > Deploy from a branch > main > / (root) > Save.
2. Open https://emanjeha.github.io/RecyclingAI/ in Chrome or Edge on a laptop (needs internet: the page
   loads TensorFlow.js and the Teachable Machine library).

A. Train the model (Teachable Machine, free, in the browser)
1. Go to teachablemachine.withgoogle.com > Get Started > Image Project > Standard image model.
2. Make classes named Paper, Plastic, Metal (and optionally Nothing = empty background).
3. Webcam > Hold to Record: 40-80 images per class from at least 6 DIFFERENT clean items per class,
   at different angles and distances, on the same plain background you will use for testing.
   Keep 2-3 items of each material OUT of training (for the familiar test).
4. Train Model. Then Export Model > Tensorflow.js > Upload (shareable link) > copy the link.
   (Or Download: you get model.json, weights.bin, metadata.json.)

B. Arduino LEDs
   Paper LED -> D9, Plastic LED -> D10, Metal LED -> D11, each through a 220 ohm resistor to GND
   (long leg to the pin). Open recycling_leds.ino in the Arduino IDE, choose Arduino Uno and the port,
   Upload. Close the Serial Monitor. The three LEDs flash once at start-up.

C. Use the page
1. Paste the model link and press Load (or choose the three downloaded files together).
2. Check the class -> LED matching (P = paper, L = plastic, M = metal, other classes = no LED).
3. Webcam. Set the confidence threshold (start at 80 %). Below it the page says "Not sure".
   A label must stay the same for a few frames before it is accepted.
4. Connect the Arduino. The page sends P, L or M (or N = all off) over USB (Web Serial).
5. Test: choose the test set (familiar / unfamiliar), hold an item in front of the camera and press its
   TRUE material. The page fills a confusion matrix for each set and compares correct, wrong and
   not-sure rates. Download the CSV for the report. "Load demo test data" = DEMONSTRATION values only.

Privacy: camera on objects only - no faces, no people, no classroom scenes. Training happens in the
browser; an uploaded model contains no images. This page never saves or sends camera pictures.

Scientific note: show an "Uncertain" result when confidence is low; do not assume a demo classifier
works on every object.
