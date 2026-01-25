// Import the functions you need from the SDKs you need
import { initializeApp } from "firebase/app";
import { getAnalytics } from "firebase/analytics";
// TODO: Add SDKs for Firebase products that you want to use
// https://firebase.google.com/docs/web/setup#available-libraries

// Your web app's Firebase configuration
// For Firebase JS SDK v7.20.0 and later, measurementId is optional
const firebaseConfig = {
  apiKey: "AIzaSyCkjkw-EPLSIFDJLvNo8UmfZCiZM0ioGpg",
  authDomain: "controle-do-led.firebaseapp.com",
  databaseURL: "https://controle-do-led-default-rtdb.firebaseio.com",
  projectId: "controle-do-led",
  storageBucket: "controle-do-led.firebasestorage.app",
  messagingSenderId: "54553362309",
  appId: "1:54553362309:web:a81e33ab592817367bceec",
  measurementId: "G-CVP9Y5ZZFB"
};

// Initialize Firebase
const app = initializeApp(firebaseConfig);
const analytics = getAnalytics(app);
const db = getDatabase();
